#!/usr/bin/env python3
#
# Generate Ninja build files for XNU
#

from concurrent.futures import ThreadPoolExecutor
import glob
import os
import re
import shlex
import subprocess
import sys

COMPONENTS = ["osfmk", "bsd", "libkern", "iokit", "pexpert", "libsa", "security"]
OSFMK_MIG_SUBDIRS = [
    "mach",
    "default_pager",
    "device",
    "mach_debug",
    "gssd",
    "kextd",
    "lockd",
    "UserNotification",
]
SYSCALL_OUT = {
    "table": "init_sysent.c",
    "names": "syscalls.c",
    "audit": "audit_kevents.c",
}
MIG_OUT_FLAGS = ("-user", "-server", "-header", "-sheader", "-iheader")
C_COMPILERS = ("clang", "clang++", "cc", "c++", "gcc", "g++")


def usage():
    print(
        "usage: %s [KERNEL_CONFIG [ARCH_CONFIG [MACHINE_CONFIG]]] [VAR=VAL ...]"
        % sys.argv[0]
    )
    print("\tDefaults: RELEASE X86_64 DEFAULT (or set TARGET_CONFIGS)")
    sys.exit(1)


def run(cmd, cwd=None, env=None, stdin_data=None, check=True):
    "run command and return stdout"
    stdin_mode = None if stdin_data is not None else subprocess.DEVNULL
    proc = subprocess.run(
        cmd,
        cwd=cwd,
        env=env,
        input=stdin_data,
        stdin=stdin_mode,
        text=True,
        capture_output=True,
    )
    if check and proc.returncode != 0:
        sys.stderr.write("error running %s:\n%s\n" % (" ".join(cmd), proc.stderr))
        sys.exit(1)
    return proc.stdout


def split_lines(text):
    "join backslash-continued lines without quadratic string concatenation"
    parts = []
    for line in text.splitlines():
        if line.endswith("\\"):
            parts.append(line[:-1])
        elif parts:
            parts.append(line)
            yield " ".join(parts).strip()
            parts.clear()
        else:
            stripped = line.strip()
            if stripped:
                yield stripped
    if parts:
        yield " ".join(parts).strip()


_DQ_TOK_RE = re.compile(r'(?:[^\s"]+|"[^"]*")+')


def fast_split(line):
    "use C str.split or regex when shell escaping/single-quotes are absent"
    if "'" not in line and "\\" not in line:
        if '"' not in line:
            return line.split()
        if line.count('"') % 2 == 0:
            return [
                t.replace('"', "") if '"' in t else t for t in _DQ_TOK_RE.findall(line)
            ]
    try:
        return shlex.split(line)
    except ValueError:
        return None


def escape_ninja(val):
    return val.replace("$", "$$")


def ninja_path(path):
    return path.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def make_cmd_formatter():
    "create a thread-local memoized command formatter for Ninja"
    cache = {}

    def format_cmd(tokens):
        out = []
        for tok in tokens:
            quoted = cache.get(tok)
            if quoted is None:
                quoted = shlex.quote(tok).replace("$", "$$")
                cache[tok] = quoted
            out.append(quoted)
        return " ".join(out)

    return format_cmd


def make_exists_checker():
    "create a thread-local scandir-backed path existence checker"
    dir_cache = {}

    def path_exists(path):
        parent, name = os.path.split(path)
        entries = dir_cache.get(parent)
        if entries is None:
            try:
                with os.scandir(parent) as it:
                    entries = {
                        entry.name
                        for entry in it
                        if not entry.is_symlink() or os.path.exists(entry.path)
                    }
            except OSError:
                entries = frozenset()
            dir_cache[parent] = entries
        return name in entries

    return path_exists


def is_compiler(tool):
    return tool in C_COMPILERS or tool.startswith(("clang-", "clang++-"))


def resolve_src(src, exists_fn, *bases):
    if os.path.isabs(src):
        return src
    for base in bases:
        cand = os.path.normpath(os.path.join(base, src))
        if exists_fn(cand):
            return cand
    return os.path.normpath(os.path.join(bases[0], src))


def parse_args(argv):
    "parse positional configs and KEY=VAL overrides"
    cli_vars = {}
    pos = []
    for arg in argv:
        if arg in ("-h", "--help"):
            usage()
        elif "=" in arg:
            key, val = arg.split("=", 1)
            cli_vars[key] = val
        else:
            pos.append(arg)

    if len(pos) > 3:
        usage()

    env = os.environ.copy()
    env.pop("LS_COLORS", None)
    env.update(cli_vars)

    target_cfgs = cli_vars.get("TARGET_CONFIGS") or env.get("TARGET_CONFIGS")
    if target_cfgs:
        parts = target_cfgs.upper().split()
        defaults = ["RELEASE", "X86_64", "DEFAULT"]
        for i, part in enumerate(parts[:3]):
            defaults[i] = part
        kcfg, acfg, mcfg = defaults
    else:

        def pick(name, idx, default):
            val = cli_vars.get(name) or env.get(name)
            if val:
                return val
            return pos[idx] if idx < len(pos) else default

        kcfg = pick("KERNEL_CONFIG", 0, "RELEASE")
        acfg = pick("ARCH_CONFIG", 1, "X86_64")
        mcfg = pick("MACHINE_CONFIG", 2, "DEFAULT")

    return kcfg.upper(), acfg.upper(), mcfg.upper(), cli_vars, env


def query_make_vars(srcroot, makefile, extra_args, env, names):
    "evaluate Make variables using a temporary inline Makefile"
    rules = ["include %s" % makefile, "__v:"]
    for name in names:
        rules.append("\t@printf '%s=%%s\\n' '$(%s)'" % (name, name))
    mk = "\n".join(rules) + "\n"

    out = run(
        ["make", "-s", "-C", srcroot, "-f", "-", "__v"] + extra_args,
        env=env,
        stdin_data=mk,
    )
    result = {}
    for line in out.splitlines():
        if "=" in line:
            key, val = line.split("=", 1)
            result[key] = val
    return result


def _newest_mtime(paths):
    newest = 0.0
    for p in paths:
        try:
            mt = os.stat(p).st_mtime
            if mt > newest:
                newest = mt
        except OSError:
            pass
    return newest


def _headers_newer_than(srcroot, stamp_mtime):
    "return True if any .h or Makefile under component dirs is newer than stamp_mtime"
    for comp in COMPONENTS:
        stack = [os.path.join(srcroot, comp)]
        while stack:
            d = stack.pop()
            try:
                with os.scandir(d) as it:
                    for e in it:
                        name = e.name
                        if e.is_dir(follow_symlinks=False):
                            stack.append(e.path)
                        elif name.endswith(".h") or name == "Makefile":
                            if e.stat(follow_symlinks=False).st_mtime > stamp_mtime:
                                return True
            except OSError:
                pass
    return False


def run_doconf(srcroot, objpath, kcfg, make_args, env, comp):
    "run doconf for a single component if its generated Makefile is stale"
    comp_obj = os.path.join(objpath, comp)
    conf_obj = os.path.join(comp_obj, "conf")
    out_mk = os.path.join(comp_obj, kcfg, "Makefile")
    conf_dir = os.path.join(srcroot, comp, "conf")

    need_doconf = not os.path.exists(out_mk)
    if not need_doconf:
        out_mt = os.stat(out_mk).st_mtime
        deps = (
            glob.glob(os.path.join(conf_dir, "MASTER*"))
            + glob.glob(os.path.join(conf_dir, "files*"))
            + glob.glob(os.path.join(conf_dir, "Makefile*"))
        )
        if _newest_mtime(deps) > out_mt:
            need_doconf = True

    if need_doconf:
        os.makedirs(conf_obj, exist_ok=True)
        print("  DOCONF  %s" % comp, flush=True)
        run(
            [
                "make",
                "-s",
                "-C",
                conf_obj,
                "MAKEFILES=%s/%s/conf/Makefile" % (srcroot, comp),
                "SOURCE=%s/%s/conf/" % (srcroot, comp),
                "RELATIVE_SOURCE_PATH=./%s/conf" % comp,
                "TARGET=%s/" % comp_obj,
                "COMPOBJROOT=%s" % comp_obj,
                "COMPONENT=%s" % comp,
            ]
            + make_args
            + [out_mk],
            env=env,
        )

    # osfmk expects compatibility symlinks in its build directory
    if comp == "osfmk":
        for name, target in (("platforms.h", "cputypes.h"), ("mach", ".")):
            link = os.path.join(comp_obj, kcfg, name)
            if not os.path.lexists(link):
                os.symlink(target, link)


def prepare_and_query(srcroot, objpath, kcfg, acfg, make_args, env, workers):
    "run setup/exporthdrs only when stale, then parallel doconf and Make variable queries"
    cpus = os.cpu_count() or 1
    makeflags = env.get("MAKEFLAGS", "")
    has_jobs = ("-j" in makeflags) or any(a.startswith("-j") for a in make_args)
    j_args = ["-j%d" % cpus] if (cpus > 1 and not has_jobs) else []

    setup_root = os.path.join(srcroot, "BUILD", "obj", "SETUP")
    setup_bins = [
        os.path.join(setup_root, rel)
        for rel in (
            "config/config",
            "decomment/decomment",
            "kextsymboltool/kextsymboltool",
            "md/md",
            "setsegname/setsegname",
        )
    ]
    if not all(os.path.exists(b) for b in setup_bins):
        print("  MAKE    setup", flush=True)
        run(["make", "-C", srcroot] + j_args + make_args + ["setup"], env=env)

    exp_dir = os.path.join(srcroot, "BUILD", "obj", "EXPORT_HDRS")
    exp_stamp = os.path.join(exp_dir, ".stamp_%s" % acfg)
    need_export = (
        env.get("FORCE_EXPORTHDRS") == "1"
        or not os.path.exists(exp_stamp)
        or _headers_newer_than(srcroot, os.stat(exp_stamp).st_mtime)
    )
    if need_export:
        print("  MAKE    exporthdrs", flush=True)
        run(
            ["make", "-C", srcroot]
            + j_args
            + make_args
            + ["INSTALL_TYPE=" + kcfg, "exporthdrs"],
            env=env,
        )
        os.makedirs(exp_dir, exist_ok=True)
        with open(exp_stamp, "w") as fp:
            fp.write("%s\n" % acfg)

    top_var_names = [
        "CC",
        "LD",
        "LDFLAGS_KERNEL",
        "LD_KERNEL_LIBS",
        "STRIP",
        "STRIP_FLAGS",
        "CFLAGS",
        "INCFLAGS",
        "NM",
        "NO_DTRACE_PLEASE",
        "BUILD_DWARF",
        "DSYMUTIL",
        "DSYMUTIL_FLAGS",
        "DSYMRESDIR",
        "CTFCONVERT",
        "CTFSCRUB",
        "CTFMERGE",
        "CTFINSERT",
        "ARCH_FLAGS_%s" % acfg,
    ]
    cfg_var_names = [
        "SYMBOL_COMPONENT_LIST",
        "SUPPORT_SYSTEM60_KEXT",
        "KEXT_CREATE_SYMBOL_SET",
    ]

    with ThreadPoolExecutor(max_workers=workers) as pool:
        doconf_futs = [
            pool.submit(run_doconf, srcroot, objpath, kcfg, make_args, env, comp)
            for comp in COMPONENTS
        ]
        top_fut = pool.submit(
            query_make_vars,
            srcroot,
            "%s/Makefile" % srcroot,
            make_args + ["TARGET=%s/" % objpath],
            env,
            top_var_names,
        )
        cfg_fut = pool.submit(
            query_make_vars,
            srcroot,
            "%s/config/Makefile" % srcroot,
            make_args
            + [
                "SOURCE=%s/config/" % srcroot,
                "TARGET=%s/" % objpath,
                "COMPONENT=config",
            ],
            env,
            cfg_var_names,
        )

        for fut in doconf_futs:
            fut.result()
        return top_fut.result(), cfg_fut.result()


def scan_mig_subdir(srcroot, osfmk_rel, make_args, env, sub):
    "scan a single osfmk subdir for MIG rules"
    osfmk_src = os.path.join(srcroot, "osfmk")
    sub_src = os.path.join(osfmk_src, sub)
    if not os.path.exists(os.path.join(sub_src, "Makefile")):
        return [], []

    out_dir = osfmk_rel if sub == "mach" else os.path.join(osfmk_rel, sub)
    os.makedirs(out_dir, exist_ok=True)

    # Combine both targets in one make -n invocation
    out = run(
        [
            "make",
            "-n",
            "-k",
            "-B",
            "VERBOSE=YES",
            "INCL_MAKEDEP=FALSE",
            "-C",
            sub_src,
            "SOURCE=%s/" % sub_src,
            "TARGET=%s/" % out_dir,
            "COMPONENT=osfmk",
        ]
        + make_args
        + ["do_build_all", "build_installhdrs_mi"],
        env=env,
        check=False,
    )

    exists_fn = make_exists_checker()
    format_cmd = make_cmd_formatter()
    mig_rules = []
    mig_hdrs = []

    for line in split_lines(out):
        if "mig" not in line:
            continue
        toks = fast_split(line)
        if not toks or os.path.basename(toks[0]) != "mig":
            continue

        defs = resolve_src(toks[-1], exists_fn, sub_src, out_dir, osfmk_src)
        outputs = []
        cmd_toks = [toks[0], "-I%s" % osfmk_rel, "-I%s" % sub_src]
        idx = 1
        while idx < len(toks) - 1:
            tok = toks[idx]
            if tok in MIG_OUT_FLAGS:
                val = toks[idx + 1]
                cmd_toks.append(tok)
                if val == "/dev/null":
                    cmd_toks.append(val)
                else:
                    out_p = (
                        val
                        if os.path.isabs(val)
                        else os.path.normpath(os.path.join(out_dir, val))
                    )
                    outputs.append(out_p)
                    cmd_toks.append(out_p)
                    if out_p.endswith(".h"):
                        mig_hdrs.append(out_p)
                idx += 2
            else:
                if tok != "-I.":
                    cmd_toks.append(tok)
                idx += 1
        cmd_toks.append(defs)

        if outputs:
            label = "osfmk/%s" % os.path.basename(outputs[0])
            mig_rules.append((outputs, defs, out_dir, format_cmd(cmd_toks), label))

    return mig_rules, mig_hdrs


def scan_component(
    srcroot, objpath, kcfg, make_args, env, base_incs_str, comp, mig_c_outs=()
):
    "scan a single component for syscall, assym, and compile rules"
    comp_dir = os.path.join(objpath, comp, kcfg)
    if not os.path.exists(os.path.join(comp_dir, "Makefile")):
        return comp, [], [], [], []

    comp_obj = os.path.join(objpath, comp)
    comp_src = os.path.join(srcroot, comp)

    mig_stdin = None
    extra_f = []
    mig_canon = {}
    if comp == "osfmk" and mig_c_outs:
        stub_lines = []
        for p in mig_c_outs:
            rel = os.path.relpath(p, comp_dir)
            stub_lines.append("./%s:;\n" % rel)
            stub_lines.append("%s:;\n" % rel)
            mig_canon[os.path.normpath(p)] = p
            mig_canon[os.path.normpath(os.path.join(comp_obj, rel))] = p
            if "/" not in rel:
                stub_lines.append("./mach/%s:;\n" % rel)
                mig_canon[os.path.normpath(os.path.join(comp_dir, "mach", rel))] = p
        mig_stdin = "".join(stub_lines)
        extra_f = ["-f", "Makefile", "-f", "-"]

    out = run(
        [
            "make",
            "-n",
            "-k",
            "-B",
            "VERBOSE=YES",
            "INCL_MAKEDEP=FALSE",
            "-C",
            comp_dir,
        ]
        + extra_f
        + [
            "SOURCE=%s/%s/" % (srcroot, comp),
            "TARGET=%s/%s/" % (objpath, comp),
            "COMPONENT=%s" % comp,
        ]
        + make_args
        + ["do_build_all"],
        cwd=comp_dir,
        env=env,
        stdin_data=mig_stdin,
        check=False,
    )

    exists_fn = make_exists_checker()
    format_cmd = make_cmd_formatter()

    sys_rules, assym_rules, cc_rules, comp_objs = [], [], [], []
    local_seen_objs = set()
    local_seen_sys = set()

    for line in split_lines(out):
        has_cc_flag = (
            (" -c " in line)
            or line.endswith(" -c")
            or (" -S " in line)
            or line.endswith(" -S")
        )
        if not has_cc_flag and "makesyscalls.sh" not in line:
            continue

        toks = fast_split(line)
        if not toks:
            continue
        tool = os.path.basename(toks[0])

        if tool == "makesyscalls.sh" and len(toks) >= 3 and toks[2] in SYSCALL_OUT:
            out_name = SYSCALL_OUT[toks[2]]
            out_p = os.path.join(comp_dir, out_name)
            if out_p not in local_seen_sys:
                local_seen_sys.add(out_p)
                sys_rules.append(
                    (out_p, toks[1], toks[0], toks[2], comp_dir, "bsd/%s" % out_name)
                )
            continue

        if not (is_compiler(tool) and ("-c" in toks or "-S" in toks)):
            continue

        src = resolve_src(toks[-1], exists_fn, comp_dir, comp_obj, comp_src)
        src = mig_canon.get(src, src)
        out_obj = None
        has_export_hdrs = False
        cmd_toks = [toks[0], "-I%s" % comp_dir]

        idx = 1
        while idx < len(toks) - 1:
            tok = toks[idx]
            if tok == "-o":
                out_obj = toks[idx + 1]
                idx += 2
            elif tok in ("-MF", "-MT"):
                idx += 2
            elif tok in ("-MD", "-freorder-blocks", "-I."):
                idx += 1
            else:
                if "EXPORT_HDRS" in tok:
                    has_export_hdrs = True
                cmd_toks.append(tok)
                idx += 1

        if out_obj is None:
            out_obj = os.path.join(
                comp_dir, "%s.o" % os.path.splitext(os.path.basename(src))[0]
            )
        elif not os.path.isabs(out_obj):
            out_obj = os.path.normpath(os.path.join(comp_dir, out_obj))

        if out_obj in local_seen_objs:
            continue
        local_seen_objs.add(out_obj)

        obj_base = os.path.basename(out_obj)
        if obj_base == "genassym.o":
            assym_s = os.path.join(comp_dir, "assym.s")
            assym_rules.append((assym_s, out_obj, "%s/assym.s" % comp))
        elif comp == "security" and obj_base == "vers.o":
            # conflicts with global version.o
            continue
        else:
            comp_objs.append(out_obj)

        if "++" in tool:
            rule = "cxx"
        elif "-DASSEMBLER" in toks:
            rule = "as"
        else:
            rule = "cc"

        tail = format_cmd(
            ["-MD", "-MF", "%s.d" % out_obj, "-MT", out_obj, "-o", out_obj, src]
        )
        if not has_export_hdrs and base_incs_str:
            cmd_str = "%s %s %s" % (format_cmd(cmd_toks), base_incs_str, tail)
        else:
            cmd_str = "%s %s" % (format_cmd(cmd_toks), tail)

        cc_rules.append((out_obj, src, rule, cmd_str, "%s/%s" % (comp, obj_base), comp))

    print("  SCAN    %s: %d objects" % (comp, len(comp_objs)))
    return comp, sys_rules, assym_rules, cc_rules, comp_objs


def scan_all_parallel(srcroot, objpath, kcfg, make_args, env, incflags, workers):
    "run MIG and component scans in parallel and merge in deterministic order"
    osfmk_rel = os.path.join(objpath, "osfmk", kcfg)
    os.makedirs(osfmk_rel, exist_ok=True)

    base_incs = [t for t in shlex.split(incflags) if t != "-I."]
    base_incs_str = make_cmd_formatter()(base_incs) if base_incs else ""

    with ThreadPoolExecutor(max_workers=workers) as pool:
        mig_futs = [
            pool.submit(scan_mig_subdir, srcroot, osfmk_rel, make_args, env, sub)
            for sub in OSFMK_MIG_SUBDIRS
        ]
        other_futs = [
            pool.submit(
                scan_component,
                srcroot,
                objpath,
                kcfg,
                make_args,
                env,
                base_incs_str,
                comp,
            )
            for comp in COMPONENTS
            if comp != "osfmk"
        ]

        mig_rules, mig_hdrs = [], []
        seen_mig_out = set()
        for fut in mig_futs:
            rules, hdrs = fut.result()
            for rule in rules:
                outputs = rule[0]
                if not any(o in seen_mig_out for o in outputs):
                    seen_mig_out.update(outputs)
                    mig_rules.append(rule)
            mig_hdrs.extend(hdrs)

        mig_c_outs = sorted(o for o in seen_mig_out if o.endswith(".c"))
        osfmk_fut = pool.submit(
            scan_component,
            srcroot,
            objpath,
            kcfg,
            make_args,
            env,
            base_incs_str,
            "osfmk",
            mig_c_outs,
        )
        comp_futs = [osfmk_fut] + other_futs

        sys_rules, assym_rules, cc_rules, all_objs = [], [], [], []
        objs_by_comp = dict((c, []) for c in COMPONENTS)
        assym_by_comp = {}
        seen_objs, seen_sys = set(), set()

        for fut in comp_futs:
            comp, c_sys, c_assym, c_cc, c_objs = fut.result()
            for entry in c_sys:
                if entry[0] not in seen_sys:
                    seen_sys.add(entry[0])
                    sys_rules.append(entry)
            for assym_s, gen_o, label in c_assym:
                assym_by_comp[comp] = assym_s
                assym_rules.append((assym_s, gen_o, label))
            for obj in c_objs:
                if obj not in seen_objs:
                    all_objs.append(obj)
                    objs_by_comp[comp].append(obj)
            for entry in c_cc:
                if entry[0] not in seen_objs:
                    seen_objs.add(entry[0])
                    cc_rules.append(entry)

    return (
        mig_rules,
        mig_hdrs,
        sys_rules,
        assym_rules,
        cc_rules,
        all_objs,
        objs_by_comp,
        assym_by_comp,
    )


def write_ninja(
    script_path,
    srcroot,
    objroot,
    objpath,
    cfg_tag,
    acfg,
    make_args,
    make_vars,
    cfg_vars,
    scan_data,
):
    "emit link.filelist, <objpath>/build.ninja, and root build.ninja"
    (
        mig_rules,
        mig_hdrs,
        sys_rules,
        assym_rules,
        cc_rules,
        all_objs,
        objs_by_comp,
        assym_by_comp,
    ) = scan_data
    os.makedirs(objpath, exist_ok=True)

    filelist = os.path.join(objpath, "link.filelist")
    with open(filelist, "w") as fp:
        fp.write("\n".join(all_objs) + "\n")

    no_dtrace = make_vars.get("NO_DTRACE_PLEASE", "1") == "1"
    build_dwarf = make_vars.get("BUILD_DWARF", "0") == "1"
    use_ctf = (not no_dtrace) and build_dwarf

    src_e, obj_e, objp_e = ninja_path(srcroot), ninja_path(objroot), ninja_path(objpath)
    ver_c, ver_o = os.path.join(objpath, "version.c"), os.path.join(
        objpath, "version.o"
    )
    last_c, last_o = os.path.join(
        srcroot, "libsa", "lastkernelconstructor.c"
    ), os.path.join(objpath, "lastkernelconstructor.o")
    sys_bin, out_bin = os.path.join(objpath, "mach_kernel.sys"), os.path.join(
        objpath, "mach_kernel"
    )
    kmods = os.path.join(srcroot, "kmods.a")
    kmods_arg = ninja_path(kmods) if os.path.exists(kmods) else ""

    ctf_suffix = ""
    if use_ctf:
        ctf_suffix = (
            " && (%s -l xnu -v -o $out.ctf $out > /dev/null && "
            "%s `cat %s/config/DtraceIgnored.symbols` $out.ctf || true)"
            % (
                escape_ninja(make_vars["CTFCONVERT"]),
                escape_ninja(make_vars["CTFSCRUB"]),
                src_e,
            )
        )

    strip_cmd = "%s %s $in -o $out" % (
        escape_ninja(make_vars.get("STRIP", "strip")),
        escape_ninja(make_vars.get("STRIP_FLAGS", "-S -x")),
    )
    if use_ctf:
        arch_flags = escape_ninja(make_vars.get("ARCH_FLAGS_%s" % acfg, ""))
        strip_cmd += (
            " && find %s/ -name '*.ctf' -size 0 -exec rm -rf {} \\;"
            " && (find %s/ -name '*.ctf' | xargs %s -l xnu -o $out -Z $out.ctfdata || true)"
            " && (%s $out %s $out.ctfdata -o $out || true) && rm -f $out.ctfdata"
            % (
                objp_e,
                objp_e,
                escape_ninja(make_vars["CTFMERGE"]),
                escape_ninja(make_vars["CTFINSERT"]),
                arch_flags,
            )
        )

    gen_deps = sorted(
        [script_path, "%s/Makefile" % srcroot, "%s/config/Makefile" % srcroot]
        + glob.glob("%s/makedefs/MakeInc.*" % srcroot)
        + glob.glob("%s/*/conf/MASTER*" % srcroot)
        + glob.glob("%s/*/conf/files*" % srcroot)
        + glob.glob("%s/*/conf/Makefile*" % srcroot)
    )
    gen_cmd = " ".join(
        shlex.quote(x) for x in [sys.executable, script_path] + make_args
    )
    dsym_resdir = escape_ninja(make_vars.get("DSYMRESDIR", "Contents/Resources"))
    cfg_ninja = os.path.join(objpath, "build.ninja")

    chunks = [
        r"""# Auto-generated (%s)
builddir = %s

rule gen_ninja
  command = %s
  generator = 1
  pool = console
  description = REGEN %s

build %s: gen_ninja %s

rule mig
  command = mkdir -p $comp_dir && cd $comp_dir && $cmd
  description = $label

rule makesyscalls
  command = cd $comp_dir && $script $in $mode 2>/dev/null > /dev/null
  description = $label

rule assym
  command = sed -e '/[@#]DEFINITION#/!d' -e 's/^.*[@#]DEFINITION#//' -e 's/\$$//' -e 'p' -e 's/#//2' -e 's/[^A-Za-z0-9_]*\([A-Za-z0-9_]*\)/ \1_NUM/2' $in > $out
  description = $label

rule cc
  command = $cmd%s
  depfile = $out.d
  deps = gcc
  description = $label

rule cxx
  command = $cmd%s
  depfile = $out.d
  deps = gcc
  description = $label

rule as
  command = $cmd
  depfile = $out.d
  deps = gcc
  description = $label

rule vers
  command = cp %s/config/version.c $out && SRCROOT=%s OBJROOT=%s %s/config/newvers.pl $out > /dev/null
  description = $label

rule kernel_kpi_exp
  command = %s/config/generate_linker_exports.sh $out $in
  description = $label

rule ld
  command = %s %s -filelist %s %s %s %s -o $out %s
  description = $label

rule dsymutil
  command = %s %s $in -o $out > /dev/null && mkdir -p $out/%s && cp %s/kgmacros $out/%s/kgmacros
  description = $label

rule strip
  command = %s
  description = $label

rule nm_syms
  command = %s -gj $in > $out
  description = $label

rule symbolset
  command = $cmd
  description = $label

"""
        % (
            cfg_tag,
            objp_e,
            escape_ninja(gen_cmd),
            cfg_tag,
            ninja_path(cfg_ninja),
            " ".join(ninja_path(d) for d in gen_deps),
            ctf_suffix,
            ctf_suffix,
            src_e,
            src_e,
            obj_e,
            src_e,
            src_e,
            escape_ninja(make_vars.get("LD", "clang++ -nostdlib")),
            escape_ninja(make_vars.get("LDFLAGS_KERNEL", "")),
            ninja_path(filelist),
            ninja_path(ver_o),
            ninja_path(last_o),
            kmods_arg,
            escape_ninja(make_vars.get("LD_KERNEL_LIBS", "-lcc_kext")),
            escape_ninja(make_vars.get("DSYMUTIL", "dsymutil")),
            escape_ninja(make_vars.get("DSYMUTIL_FLAGS", "")),
            dsym_resdir,
            src_e,
            dsym_resdir,
            strip_cmd,
            escape_ninja(make_vars.get("NM", "nm")),
        )
    ]

    for out_p, master, script, mode, cdir, label in sys_rules:
        cdir_p, script_p = ninja_path(cdir), ninja_path(script)
        chunks.append(
            "build %s: makesyscalls %s | %s\n  comp_dir = %s\n  script = %s\n  mode = %s\n  label = %s\n\n"
            % (
                ninja_path(out_p),
                ninja_path(master),
                script_p,
                cdir_p,
                script_p,
                mode,
                label,
            )
        )

    for outs, defs, cdir, cmd_s, label in mig_rules:
        chunks.append(
            "build %s: mig %s\n  comp_dir = %s\n  cmd = %s\n  label = %s\n\n"
            % (
                " ".join(ninja_path(o) for o in outs),
                ninja_path(defs),
                ninja_path(cdir),
                cmd_s,
                label,
            )
        )

    chunks.append(
        "build mig_headers: phony %s\n\n" % " ".join(ninja_path(h) for h in mig_hdrs)
    )

    for assym_s, gen_o, label in assym_rules:
        chunks.append(
            "build %s: assym %s\n  label = %s\n\n"
            % (ninja_path(assym_s), ninja_path(gen_o), label)
        )

    assym_ninja = dict(
        (comp, " " + ninja_path(path)) for comp, path in assym_by_comp.items()
    )
    mig_c_srcs = set()
    for outs, _defs, _cdir, _cmd_s, _label in mig_rules:
        for o in outs:
            if o.endswith(".c"):
                mig_c_srcs.add(o)
    mig_warn_flags = (
        " -Wno-unused-local-typedef -Wno-shorten-64-to-32"
        " -Wno-tautological-overlap-compare"
    )
    for obj, src, rule, cmd_s, label, comp in cc_rules:
        extra = assym_ninja.get(comp, "") if rule == "as" else ""
        if src in mig_c_srcs:
            # Inject MIG-specific warning suppressions before trailing -MD/-o/src
            md_idx = cmd_s.rfind(" -MD ")
            if md_idx != -1:
                cmd_s = cmd_s[:md_idx] + mig_warn_flags + cmd_s[md_idx:]
            else:
                cmd_s = cmd_s + mig_warn_flags
        chunks.append(
            "build %s: %s %s || mig_headers%s\n  cmd = %s\n  label = %s\n\n"
            % (ninja_path(obj), rule, ninja_path(src), extra, cmd_s, label)
        )

    base_cc = "%s -c %s %s" % (
        make_vars.get("CC", "clang"),
        escape_ninja(make_vars.get("CFLAGS", "").replace("-freorder-blocks", "")),
        escape_ninja(make_vars.get("INCFLAGS", "")),
    )
    ver_c_p, ver_o_p = ninja_path(ver_c), ninja_path(ver_o)
    last_c_p, last_o_p = ninja_path(last_c), ninja_path(last_o)
    all_objs_str = " ".join(ninja_path(o) for o in all_objs)

    kpi_rule_s = ""
    kpi_order_dep = ""
    if cfg_tag.split("_", 1)[0] == "RELEASE" and acfg == "ARM":
        kpi_exp = os.path.join(objpath, "kernel-kpi.exp")
        exp_inputs = []
        for sname in (
            "BSDKernel",
            "IOKit",
            "Libkern",
            "MACFramework",
            "Mach",
            "Private",
            "Unsupported",
        ):
            for suffix in (".exports", ".%s.exports" % acfg.lower()):
                ep = os.path.join(srcroot, "config", sname + suffix)
                if os.path.exists(ep):
                    exp_inputs.append(ninja_path(ep))
        kpi_rule_s = "build %s: kernel_kpi_exp %s\n  label = kernel-kpi.exp\n\n" % (
            ninja_path(kpi_exp),
            " ".join(exp_inputs),
        )
        kpi_order_dep = " || " + ninja_path(kpi_exp)

    chunks.append(
        "%s"
        "build %s: vers %s/config/version.c %s/config/MasterVersion\n  label = version.c\n\n"
        "build %s: cc %s || mig_headers\n  cmd = %s -MD -MF %s.d -MT %s -o %s %s\n  label = version.o\n\n"
        "build %s: cc %s || mig_headers\n  cmd = %s -MD -MF %s.d -MT %s -o %s %s\n  label = lastkernelconstructor.o\n\n"
        "build %s: ld %s %s %s%s\n  label = mach_kernel.sys\n\n"
        "build %s: strip %s\n  label = mach_kernel\n\n"
        % (
            kpi_rule_s,
            ver_c_p,
            src_e,
            src_e,
            ver_o_p,
            ver_c_p,
            base_cc,
            ver_o_p,
            ver_o_p,
            ver_o_p,
            ver_c_p,
            last_o_p,
            last_c_p,
            base_cc,
            last_o_p,
            last_o_p,
            last_o_p,
            last_c_p,
            ninja_path(sys_bin),
            all_objs_str,
            ver_o_p,
            last_o_p,
            kpi_order_dep,
            ninja_path(out_bin),
            ninja_path(sys_bin),
        )
    )

    default_targets = [out_bin]
    if build_dwarf:
        dsym_bin = "%s.dSYM" % sys_bin
        chunks.append(
            "build %s: dsymutil %s | %s/kgmacros\n  label = mach_kernel.sys.dSYM\n\n"
            % (
                ninja_path(dsym_bin),
                ninja_path(sys_bin),
                src_e,
            )
        )
        default_targets.append(dsym_bin)

    sym_sets = cfg_vars.get("SYMBOL_COMPONENT_LIST", "").split()
    sym_targets = []
    if sym_sets:
        allsyms = os.path.join(objpath, "allsymbols")
        chunks.append(
            "build %s: nm_syms %s\n  label = allsymbols\n\n"
            % (ninja_path(allsyms), ninja_path(out_bin))
        )

        kextsymboltool = cfg_vars.get(
            "KEXT_CREATE_SYMBOL_SET", "%s/SETUP/kextsymboltool/kextsymboltool" % objroot
        )
        arch_flags = make_vars.get("ARCH_FLAGS_%s" % acfg, "")
        support_sym60 = cfg_vars.get("SUPPORT_SYSTEM60_KEXT", "0") == "1"
        acfg_lc = acfg.lower()

        for sname in sym_sets:
            out_sym = os.path.join(objpath, "%s.symbolset" % sname)
            exp_paths = [
                os.path.join(srcroot, "config", "%s.exports" % sname),
                os.path.join(srcroot, "config", "%s.%s.exports" % (sname, acfg_lc)),
            ]
            deps = [allsyms] + [p for p in exp_paths if os.path.exists(p)]

            if sname == "System6.0" and not support_sym60:
                scmd = ": > %s" % shlex.quote(out_sym)
            else:
                exps = " ".join("-export %s" % shlex.quote(p) for p in deps[1:])
                scmd = "%s %s -import %s %s -output %s > /dev/null" % (
                    shlex.quote(kextsymboltool),
                    arch_flags,
                    shlex.quote(allsyms),
                    exps,
                    shlex.quote(out_sym),
                )
            chunks.append(
                "build %s: symbolset %s\n  cmd = %s\n  label = %s.symbolset\n\n"
                % (
                    ninja_path(out_sym),
                    " ".join(ninja_path(d) for d in deps),
                    escape_ninja(scmd),
                    sname,
                )
            )
            sym_targets.append(out_sym)
        default_targets.extend(sym_targets)

    for comp, cobjs in objs_by_comp.items():
        if cobjs:
            chunks.append(
                "build %s: phony %s\n" % (comp, " ".join(ninja_path(o) for o in cobjs))
            )
    chunks.append("build mach_kernel.sys: phony %s\n" % ninja_path(sys_bin))
    chunks.append("build mach_kernel: phony %s\n" % ninja_path(out_bin))
    if sym_targets:
        chunks.append(
            "build symbolsets: phony %s\n"
            % " ".join(ninja_path(s) for s in sym_targets)
        )
    chunks.append("\ndefault %s\n" % " ".join(ninja_path(t) for t in default_targets))

    with open(cfg_ninja, "w") as fp:
        fp.write("".join(chunks))

    with open(os.path.join(srcroot, "build.ninja"), "w") as fp:
        fp.write("# Active config: %s\ninclude %s\n" % (cfg_tag, ninja_path(cfg_ninja)))


def main():
    script_path = os.path.abspath(__file__)
    srcroot = os.path.normpath(os.path.join(os.path.dirname(script_path), ".."))
    kcfg, acfg, mcfg, cli_vars, env = parse_args(sys.argv[1:])

    objroot = os.path.join(srcroot, "BUILD", "obj")
    cfg_tag = (
        "%s_%s" % (kcfg, acfg) if mcfg == "DEFAULT" else "%s_%s_%s" % (kcfg, acfg, mcfg)
    )
    objpath = os.path.join(objroot, cfg_tag)

    if acfg == "ARM" and "PLATFORM" not in cli_vars and "PLATFORM" not in os.environ:
        env["PLATFORM"] = "iPhoneOS"

    env.update(
        {
            "SRCROOT": srcroot,
            "VERSDIR": srcroot,
            "OBJROOT": objroot,
            "DSTROOT": os.path.join(srcroot, "BUILD", "dst"),
            "SYMROOT": os.path.join(srcroot, "BUILD", "sym"),
            "MakeInc_cmd": "%s/makedefs/MakeInc.cmd" % srcroot,
            "MakeInc_def": "%s/makedefs/MakeInc.def" % srcroot,
            "MakeInc_rule": "%s/makedefs/MakeInc.rule" % srcroot,
            "MakeInc_dir": "%s/makedefs/MakeInc.dir" % srcroot,
            "NO_DTRACE_PLEASE": env.get("NO_DTRACE_PLEASE", "1"),
            "ARCH_CONFIG_LC": acfg.lower(),
            "COMPONENT_LIST_UC": "OSFMK BSD LIBKERN IOKIT PEXPORT LIBSA SECURITY",
            "TARGET_CONFIGS_UC": "%s %s %s" % (kcfg, acfg, mcfg),
            "MAKEJOBS": env.get("MAKEJOBS", "-j%d" % (os.cpu_count() or 4)),
        }
    )
    make_args = [
        "KERNEL_CONFIG=%s" % kcfg,
        "ARCH_CONFIG=%s" % acfg,
        "MACHINE_CONFIG=%s" % mcfg,
    ]
    for key, val in cli_vars.items():
        if key not in ("KERNEL_CONFIG", "ARCH_CONFIG", "MACHINE_CONFIG"):
            make_args.append("%s=%s" % (key, val))

    workers = max(4, min(16, (os.cpu_count() or 4) * 2))
    make_vars, cfg_vars = prepare_and_query(
        srcroot, objpath, kcfg, acfg, make_args, env, workers
    )
    scan_data = scan_all_parallel(
        srcroot, objpath, kcfg, make_args, env, make_vars.get("INCFLAGS", ""), workers
    )
    write_ninja(
        script_path,
        srcroot,
        objroot,
        objpath,
        cfg_tag,
        acfg,
        make_args,
        make_vars,
        cfg_vars,
        scan_data,
    )


if __name__ == "__main__":
    main()
