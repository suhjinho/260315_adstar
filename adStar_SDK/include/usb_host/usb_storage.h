
int USB_GetSectorCount();
int USB_GetSectorSize();
int read_disk (__u32 startblock, __u32 getsize, __u8 * bufptr);
int write_disk (__u32 startblock, __u32 getsize, __u8 * bufptr);
