#ifndef _ARM_ENDIAN_H_
#define _ARM_ENDIAN_H_

#define LITTLE_ENDIAN 1234
#define BIG_ENDIAN 4321
#define PDP_ENDIAN 3412
#define BYTE_ORDER LITTLE_ENDIAN
#define ENDIAN LITTLE

#ifndef ntohs
static inline unsigned short ntohs(unsigned short x)
{
    return __builtin_bswap16(x);
}
#endif
#ifndef htons
    #define htons ntohs
#endif
#ifndef ntohl
static inline unsigned long ntohl(unsigned long x)
{
    return __builtin_bswap32((uint32_t)x);
}
#endif
#ifndef htonl
    #define htonl ntohl
#endif

#define NTOHL(x) (x) = ntohl((unsigned long)(x))
#define NTOHS(x) (x) = ntohs((unsigned short)(x))
#define HTONL(x) (x) = htonl((unsigned long)(x))
#define HTONS(x) (x) = htons((unsigned short)(x))

#endif /* _ARM_ENDIAN_H_ */
