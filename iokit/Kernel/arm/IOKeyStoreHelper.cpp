#include <IOKit/IOLib.h>
#include <IOKit/IOMemoryDescriptor.h>

IOMemoryDescriptor *IOGetBootKeyStoreData(void);
void IOSetKeyStoreData(IOMemoryDescriptor *data);

static IOMemoryDescriptor *gKeyStoreData = NULL;

void IOSetKeyStoreData(IOMemoryDescriptor *data)
{
    gKeyStoreData = data;
}

IOMemoryDescriptor *IOGetBootKeyStoreData(void)
{
    IOMemoryDescriptor *data = gKeyStoreData;
    gKeyStoreData = NULL;
    return data;
}
