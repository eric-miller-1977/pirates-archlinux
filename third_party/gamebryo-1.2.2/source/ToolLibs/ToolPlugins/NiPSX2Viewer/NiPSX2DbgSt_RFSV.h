// This code has been adapted/modified from the original source.
// The original copyrights follow:  

/* SCEI CONFIDENTIAL
 "PlayStation 2" Artist Tool Sound Previewer Release 1.0
 */
/*          Copyright (C) 2000 Sony Computer Entertainment
 *          All Right Reserved
 *
 * rfsv.h - Definitions for Remote File Server
 */


#define DEFAULT_PORT_NAME   "8420"

//#ifdef linux
#define LBUF_SIZE       0x10000     /* 64KB */
#define OPEN_MAX        100
#define MAXHOSTNAMELEN  50

typedef struct {
    char buf[LBUF_SIZE], *ptr;
    int len;
} LBUF;

typedef struct link {
    struct link *forw, *back;
    struct sockaddr_in lsin;
    int flag, s;
    LBUF rbuf, sbuf;
    int handle_map[OPEN_MAX];

    int open_count;
    int close_count;
    int read_count;
    int write_count;
    int seek_count;

    int read_bytes;
    int write_bytes;
} LINK;


#define LF_RCVENB   0x01
#define LF_SNDENB   0x02
//#endif

extern char *stamp_str;

typedef unsigned char byte; /*  8bit */
typedef unsigned short half;    /* 16bit */
typedef unsigned int word;  /* 32bit */

#if !defined(LITTLE_ENDIAN)
#define LITTLE_ENDIAN       1234
#endif
#if !defined(BIG_ENDIAN)
#define BIG_ENDIAN      4321
#endif

#if defined(__i386__) || defined(__alpha__) \
    || (defined(__mips__) && (defined(MIPSEL) || defined(__MIPSEL__)))
#define HOST_BYTE_ORDER     LITTLE_ENDIAN
#endif

#if defined(__mc68000__) || defined(__sparc__) || defined(sparc) \
    || (defined(__mips__) && (defined(MIPSEB) || defined(__MIPSEB__))) \
    || defined(machintosh)
#define HOST_BYTE_ORDER     BIG_ENDIAN
#endif

//#if !defined(HOST_BYTE_ORDER)
//  error unknown architecture
//#endif

#define TARGET_BYTE_ORDER   LITTLE_ENDIAN

#if TARGET_BYTE_ORDER == HOST_BYTE_ORDER
#define hton_half(v)        (v)
#define hton_word(v)        (v)
#define ntoh_half(v)        (v)
#define ntoh_word(v)        (v)
#else   /* HOST_BYTE_ORDER == TARGET_BYTE_ORDER */
/*#define swap_half(v)      (half)({ half _hv = (v);        \
          ((byte)((half)_hv >> 8) << 0)             \
        | ((byte)((half)_hv >> 0) << 8);        })
#define swap_word(v)        (word) { word _wv = (v);        \
          ((byte)((word)_wv >> 24) <<  0)           \
        | ((byte)((word)_wv >> 16) <<  8)           \
        | ((byte)((word)_wv >>  8) << 16)           \
        | ((byte)((word)_wv >>  0) << 24);      }
#define hton_half(v)        swap_half(v)
#define hton_word(v)        swap_word(v)
#define ntoh_half(v)        swap_half(v)
#define ntoh_word(v)        swap_word(v)    */
#endif  /* HOST_BYTE_ORDER == TARGET_BYTE_ORDER */

typedef struct {
    half length;
    half reserved;
    half protocol;
    byte source;
    byte destination;
} DECI2_HDR;

#define DRFP_CODE_OPEN      0 /* + seq + flag   + fname     */
#define DRFP_CODE_OPENR     1 /* + seq + result + fd        */
#define DRFP_CODE_CLOSE     2 /* + seq + fd             */
#define DRFP_CODE_CLOSER    3 /* + seq + result         */
#define DRFP_CODE_READ      4 /* + seq + fd     + len       */
#define DRFP_CODE_READR     5 /* + seq + result + len + data    */
#define DRFP_CODE_WRITE     6 /* + seq + fd     + len + data    */
#define DRFP_CODE_WRITER    7 /* + seq + result + len       */
#define DRFP_CODE_SEEK      8 /* + seq + fd     + off + base    */
#define DRFP_CODE_SEEKR     9 /* + seq + result + pos       */

#define DRFP_RDONLY 0x0001
#define DRFP_WRONLY 0x0002
#define DRFP_RDWR   0x0003
#define DRFP_CREAT  0x0200
#define DRFP_TRUNC  0x0400
#define DRFP_EXCL   0x0800

#define DRFP_OK     0
#define DRFP_EACCES 13  // EACCES
#define DRFP_EDQUOT 122 // EDQUOT
#define DRFP_EEXIST 17  // EEXIST
#define DRFP_ENOENT 2   // ENOENT
#define DRFP_ENOSPC 28  // ENOSPC
#define DRFP_ENFILE 23  // ENFILE
#define DRFP_EROFS  30  // EROFS
#define DRFP_EBADF  9   // EBADF
#define DRFP_EIO    5   // EIO
#define DRFP_EISDIR 21  // EISDIR
#define DRFP_UNDEF  0xffff

