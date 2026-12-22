// This code has been adapted/modified from the original source.
// The original copyrights follow:  

/* SCEI CONFIDENTIAL
 "PlayStation 2" Artist Tool File Server Release 1.0
 */
/*
 *  Copyright (C) 2000 Sony Computer Entertainment Inc.
 *  All Right Reserved
 */
/* 
 * WinSock version converted from Linux by Jeb, Silicon Dreams Studio Ltd July 2000 
*/

#include "stdafx.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <conio.h>
#include <ctype.h>
#include <fcntl.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/stat.h>
#include <winsock.h>
#include <io.h>
#include <errno.h>
#include <tchar.h>
#include <process.h>

#include "NiPSX2DbgSt_RFSV.h"

int RFSVMain(char* szChar); 

bool gbShutdown = 0;


extern HANDLE ghThreadEvent;
extern bool gbShutdown;

static char *program_name;
static struct { LINK *head, *tail; } links = { NULL, NULL };

#define MAXPATHLEN 1024

WORD wVersionRequestedRFSV;
WSADATA wsaDataRFSV;

#define hton_half(v)        (v)
#define hton_word(v)        (v)
#define ntoh_half(v)        (v)
#define ntoh_word(v)        (v)

#define bcopy(s,d,n)    memcpy((d),(s),(n))


void dump_byte(char *label, void *ptr, int len)
{
    u_char *p = (u_char *)ptr;
    int i;

    char pBuf[80];

    if(label != NULL)
    {
        if(label[0] != '\0')
            printf("%s: ", label);
        for(i = 0; i < len; i++)
        {
            sprintf(pBuf,"%02x%s", p[i], (i < len - 1)? " ": "\n");
            printf("%02x%s", p[i], (i < len - 1)? " ": "\n");
        }
    }
    else while(0 < len)
    {
        for(i = 0; i < 16; i++)
        {
            sprintf(pBuf,((i < len)? "%02x ": "   "), p[i]);
            printf(((i < len)? "%02x ": "   "), p[i]);
        }
        for(printf("  "), i = 0; i < 16 && i < len; i++)
        {
            sprintf(pBuf,"%c", (0x20 <= p[i] && p[i] < 0x7f)? p[i]: '.');
            printf("%c", (0x20 <= p[i] && p[i] < 0x7f)? p[i]: '.');
        }

        printf("\n"), p += 16, len -= 16;
    }
}

static int msg(char *fmt, ...)
{
    va_list ap;
    int f_sys = 0;

    printf("%s: ", program_name);
    va_start(ap, fmt);
    if(*fmt == '!')
        f_sys = *fmt++;
    vprintf(fmt, ap);
    if(f_sys)
        printf(" - %s", strerror(errno));
    printf("\n");
    va_end(ap);
    return(-1);
}

static int scan_digit(char *s, int *pv)
{
    int v;

    if(!isdigit(*s))
        return(-1);
    for(v = 0; *s != '\0'; s++)
    {
        if(!isdigit(*s))
            return(-1);
        v = v * 10 + *s - '0';
    }
    *pv = v;
    return(0);
}

static int scan_addr(char *name, struct sockaddr_in *lsin)
{
    char hostname[MAXHOSTNAMELEN], *hostp, *portp;
    struct hostent *he;
    struct servent *se;
    int len, val;
    u_long temp;

    if(NULL != (portp = strchr(name, ':')))
    {
        if(sizeof(hostname) - 1 < (len = portp - name))
            len = sizeof(hostname) - 1;
        strncpy(hostname, name, len);
        hostname[len] = '\0';
        hostp = (hostname[0] == '\0')? NULL: hostname;
        ++portp;
    }
    else
        hostp = NULL, portp = name;
    memset(lsin, 0, sizeof(lsin));
    lsin->sin_family = AF_INET;
    if(hostp == NULL)
        lsin->sin_addr.s_addr = INADDR_ANY;
    else if((u_long)-1 != (temp = inet_addr(hostp)))
        lsin->sin_addr.s_addr = temp;
    else if(NULL == (he = gethostbyname(hostp)))
        return(msg("unknown host (%s)", hostp));
    else
    {
        lsin->sin_family = he->h_addrtype;
//      memcpy((caddr_t)&lsin->sin_addr, he->h_addr, he->h_length);
        memcpy(&lsin->sin_addr, he->h_addr, he->h_length);
    }
    if(0 > scan_digit(portp, &val))
    {
        if(NULL == (se = getservbyname(portp, "tcp")))
            return(msg("unknown port (%s)", portp));
        lsin->sin_port = se->s_port;
    }else
        lsin->sin_port = htons(val);
    return(0);
}

static LINK *alloc_link(void)
{
    LINK *p;
    int i;

    if(NULL == (p = (LINK *)malloc(sizeof(*p))))
        return(msg("!malloc"), NULL);
    memset(p, 0, sizeof(*p));
    p->flag = LF_RCVENB;
    p->s = -1;
    p->rbuf.ptr = p->rbuf.buf, p->rbuf.len = 0;
    p->sbuf.ptr = p->sbuf.buf, p->sbuf.len = 0;
    for(i = 0; i < OPEN_MAX; i++)
        p->handle_map[i] = -1;
    (((p->back = links.tail) != NULL)? p->back->forw: links.head) = p;
    p->forw = NULL, links.tail = p;
    return(p);
}

static int close_link(LINK *p)
{
    int i;

    msg("closed %s:%d (O=%d C=%d R=%d W=%d S=%d R/W=%d/%d)",
        inet_ntoa(p->lsin.sin_addr), ntohs(p->lsin.sin_port),
        p->open_count, p->close_count, p->read_count, p->write_count,
        p->seek_count, p->read_bytes, p->write_bytes);
    if(0 <= p->s)
//      _close(p->s);
        closesocket(p->s);
    ((p->forw != NULL)? p->forw->back: links.tail) = p->back;
    ((p->back != NULL)? p->back->forw: links.head) = p->forw;
    for(i = 0; i < OPEN_MAX; i++)
        if(0 <= p->handle_map[i])
//          (void)_close(p->handle_map[i]);
            (void)closesocket(p->handle_map[i]);
    free(p);
    return(-1);
}

static int setup_net(int s)
{
        struct protoent *protoent;
        int hold;

//#define SIGPIPE 13

//  signal(SIGPIPE, SIG_IGN);
        if(hold = 1, 0 > setsockopt(s, SOL_SOCKET, SO_KEEPALIVE,
                        (char *)&hold, sizeof(hold)))
                return(msg("setsockopt(KEEPALIVE) - %s", strerror(errno)));
        if(NULL == (protoent = getprotobyname("tcp")))
                return(msg("getprotobyname(tcp) - %s", strerror(errno)));
#if defined(TCP_NODELAY)
        if(hold = 1, 0 > setsockopt(s, protoent->p_proto, TCP_NODELAY,
                        (char *)&hold, sizeof(hold)))
                return(msg("setsockopt(TCP_NODELAY) - %s", strerror(errno)));
#endif  /* TCP_NODELAY */
#if defined(IP_TOS)
#if !defined(IPTOS_NODELAY)
#define IPTOS_NODELAY   0x10
#endif  /* !IPTOS_NODELAY */
        if(NULL == (protoent = getprotobyname("ip")))
                return(msg("getprotobyname(ip) - %s", strerror(errno)));
        if(hold = IPTOS_NODELAY, 0 > setsockopt(s, protoent->p_proto, IP_TOS,
                        (char *)&hold, sizeof(hold)) )//&& errno != ENOPROTOOPT)
                msg("setsockopt(IP_TOS) - %s (ignored)", strerror(errno));
#endif  /* IP_TOS */
/*        if(-1 == (flag = fcntl(s, F_GETFL, 0)))
                return(msg("fcntl(F_GETFL) - %s", strerror(errno)));
        flag |= O_NONBLOCK;
        if(0 > fcntl(s, F_SETFL, flag))
                return(msg("fcntl(F_SETFL) - %s", strerror(errno)));    */

// iocntl !!!

        return(0);
}

static int listen_net(struct sockaddr_in *lsin)
{
    int s, hold;

    hold=1;
    if(0 > (s = socket(AF_INET, SOCK_STREAM, 0)))
        return(msg("!socket"));

    if(hold = 1, 0 > setsockopt(s, SOL_SOCKET, SO_REUSEADDR,
            (char *)&hold, sizeof(hold)))
        return(closesocket(s), msg("!setsockopt"));
//      return(_close(s), msg("!setsockopt"));
    if(0 > bind(s, (struct sockaddr *)lsin, sizeof(*lsin)))
        return(closesocket(s), msg("!bind"));
//      return(_close(s), msg("!bind"));
    if(0 > listen(s, 5))
        return(closesocket(s), msg("!listen"));
//      return(_close(s), msg("!listen"));
    return(s);
}

static int accept_net(int s)
{
    size_t len = sizeof(struct sockaddr_in);
    LINK *p;

    if(NULL == (p = alloc_link()))
        return(-1);
    if(0 > (p->s = accept(s, (struct sockaddr *)&p->lsin, (int *)&len)))
        return(msg("!accept"), close_link(p));
    if(0 > setup_net(p->s))
        return(close_link(p));
    msg("accept %s:%d",
        inet_ntoa(p->lsin.sin_addr), ntohs(p->lsin.sin_port));
    return(0);
}

static int alloc_handle(LINK *p)
{
    int i;

    for(i = 0; i < OPEN_MAX; i++)
        if(p->handle_map[i] < 0)
            return(i);
    return(-1);
}

static int handle_to_fd(LINK *p, int handle)
{
    if(handle < 0 || OPEN_MAX <= handle)
        return(-1);
    return(p->handle_map[handle]);
}

static int send_drfp(LINK *p, DECI2_HDR *rdh, word code, word seq, word result,
        word arg3, byte *data)
{
    DECI2_HDR hdr;
    int n = sizeof(word);
    word wv;
    char *dp;

#if defined(DEBUG)
    switch(code)
    {
    case DRFP_CODE_OPENR:
        printf("OPENR  seq=%x r=%x fd=%x\n", seq, result, arg3);
        break;
    case DRFP_CODE_CLOSER:
        printf("CLOSER seq=%x r=%x\n", seq, result);
        break;
    case DRFP_CODE_READR:
        printf("READR  seq=%x r=%x len=%x\n", seq, result, arg3);
        break;
    case DRFP_CODE_WRITER:
        printf("WRITER seq=%x r=%x len=%x\n", seq, result, arg3);
        break;
    case DRFP_CODE_SEEKR:
        printf("SEEKR  seq=%x r=%x pos=%x\n", seq, result, arg3);
        break;
    default:
        printf("Unknown send_drfp Request");
        break;
    }
#endif
    if(n = sizeof(word) * 3, code != DRFP_CODE_CLOSER)
        if(n += sizeof(word), code == DRFP_CODE_READR)
            n += arg3;
    if(sizeof(p->sbuf.buf) < sizeof(DECI2_HDR) + n)
            return(-1);
    dp = p->sbuf.buf;
    hdr.length = sizeof(hdr) + n;
    hdr.reserved = 0;
    hdr.protocol = rdh->protocol;
    hdr.source = rdh->destination;
    hdr.destination = rdh->source;
    bcopy((char *)&hdr, dp, sizeof(hdr)), dp += sizeof(hdr);
    wv = hton_word(code), bcopy((char *)&wv, dp, sizeof(wv)), dp += sizeof(wv);
    wv = hton_word(seq), bcopy((char *)&wv, dp, sizeof(wv)), dp += sizeof(wv);
    wv = hton_word(result), bcopy((char *)&wv, dp, sizeof(wv)), dp += sizeof(wv);
    if(code != DRFP_CODE_CLOSER)
    {
        wv = hton_word(arg3), bcopy((char *)&wv, dp, sizeof(wv));
        dp += sizeof(wv);
        if(code == DRFP_CODE_READR && data != NULL)
            bcopy((char *)data, dp, arg3);
    }
    p->sbuf.len = sizeof(DECI2_HDR) + n;
    p->flag |= LF_SNDENB;
    p->flag &= ~LF_RCVENB;
    return(0);
}

static word drfp_flag(word flag, word *pmode)
{
    word r = 0;

    switch(flag & DRFP_RDWR)
    {
    case DRFP_RDONLY:
        r = O_RDONLY;
        break;
    case DRFP_WRONLY:
        r = O_WRONLY;
        break;
    case DRFP_RDWR:
        r = O_RDWR;
        break;
    }
    if(flag & DRFP_CREAT)
        r |= O_CREAT;
    if(flag & DRFP_TRUNC)
        r |= O_TRUNC;
    if(flag & DRFP_EXCL)
        r |= O_EXCL;
    if((*pmode = ((flag >> 16) & 0xffff)) == 0)
        *pmode = 0666;
    r|=_O_BINARY;
    return(r);
}

static word drfp_err(word err)
{
    word r = (err << 16);

    switch(err)
    {
    case EACCES:    r |= DRFP_EACCES;   break;
    case WSAEDQUOT: r |= DRFP_EDQUOT;   break;
    case EEXIST:    r |= DRFP_EEXIST;   break;
    case ENOENT:    r |= DRFP_ENOENT;   break;
    case ENOSPC:    r |= DRFP_ENOSPC;   break;
    case ENFILE:    r |= DRFP_ENFILE;   break;
    case EROFS: r |= DRFP_EROFS;    break;
    case EBADF: r |= DRFP_EBADF;    break;
    case EIO:   r |= DRFP_EIO;      break;
    case EISDIR:    r |= DRFP_EISDIR;   break;
    default:    r |= DRFP_UNDEF;    break;
    }
    return(r);
}

static word drfp_base(word base)
{
    switch(base)
    {
    case 0: return(SEEK_SET);
    case 1: return(SEEK_CUR);
    case 2: return(SEEK_END);
    }
    return(SEEK_SET);
}

static int recv_drfp_open(LINK *p, DECI2_HDR *dh, word *args, int arglen)
{
    word seq, flag, mode, result;
    char *name;
    int r, handle = -1;
    char path[MAXPATHLEN + 1];
    struct stat stbuf;

    if(arglen < sizeof(seq) + sizeof(flag) + 1)
        return(-1);
    seq = ntoh_word(*args++);   
    flag = ntoh_word(*args++);  
    name = (char *)args;
#if defined(DEBUG)
    char acStr[80];
    sprintf(acStr, "OPEN   seq=%x flag=%x name=%s\n", seq, flag, name);
    OutputDebugString(acStr);
#endif

    flag = drfp_flag(flag, &mode);
    strcpy(path, name);

    result = 0;
    if(0 > (r = _open(path, flag, mode)))
    {
        result = drfp_err(errno);
    }
    else
    {
        if(0 > fstat(r, &stbuf))
            result = drfp_err(errno);
        //      else if(S_ISDIR(stbuf.st_mode))
        else if (0) //if(IsDirectory(stbuf.st_mode))
            result = drfp_err(EISDIR);
        else if(0 > (handle = alloc_handle(p)))
            result = drfp_err(EMFILE);
        else
            p->handle_map[handle] = r;
        
        if(result)
            (void)_close(r);
    }
    return(send_drfp(p, dh, DRFP_CODE_OPENR, seq, result, handle, NULL));
}

static int recv_drfp_close(LINK *p, DECI2_HDR *dh, word *args, int arglen)
{
    word seq, result;
    int handle, fd;

    if(arglen != sizeof(word) * 2)
        return(-1);
    seq = ntoh_word(*args++);
    handle = ntoh_word(*args++);
#if defined(DEBUG)
    printf("CLOSE  seq=%x fd=%x\n", seq, handle);
#endif

    if(0 > (fd = handle_to_fd(p, handle)))
        result = drfp_err(EBADF);
    else
    {
        result = 0, p->handle_map[handle] = -1;
        if(0 > _close(fd))
            result = drfp_err(errno);
    }
    return(send_drfp(p, dh, DRFP_CODE_CLOSER, seq, result, 0, NULL));
}

static int recv_drfp_read(LINK *p, DECI2_HDR *dh, word *args, int arglen)
{
    word seq, len, result;
    byte *data = NULL;
    int r, handle, fd;

    if(arglen != sizeof(word) * 3)
        return(-1);
    seq = ntoh_word(*args++);
    handle = ntoh_word(*args++);
    len = ntoh_word(*args++);
#if defined(DEBUG)
    printf("READ   seq=%x fd=%x len=%x\n", seq, handle, len);
#endif

    if(0 > (fd = handle_to_fd(p, handle)))
        result = drfp_err(EBADF);
    else
    {
        if(NULL == (data = (unsigned char *)malloc(len)))
            result = drfp_err(ENOMEM);
        else if(0 > (r = _read(fd, data, len)))
            result = drfp_err(errno), len = 0;
        else
        {
            p->read_bytes += r;
            result = 0, len = r;
        }
    }
    r = send_drfp(p, dh, DRFP_CODE_READR, seq, result, len, data);
    if(data != NULL)
        free(data);
    else 
        return(r);
    return(r);
}

static int recv_drfp_write(LINK *p, DECI2_HDR *dh, word *args, int arglen)
{
    word seq, len, result;
    byte *data;
    int r, handle, fd;

    if(arglen < sizeof(word) * 3)
        return(-1);
    seq = ntoh_word(*args++);
    handle = ntoh_word(*args++);
    len = ntoh_word(*args++);
#if defined(DEBUG)
    printf("WRITE  seq=%x fd=%x len=%x\n", seq, handle, len);
#endif

    if(0 > (fd = handle_to_fd(p, handle)))
        result = drfp_err(EBADF);
    else
    {
        data = (byte *)args++;
        if(len != arglen - sizeof(word) * 3)
            return(-1);
        if(0 > (r = write(fd, data, len)))
            result = drfp_err(errno), len = 0;
        else
        {
            p->write_bytes += r;
            result = 0, len = r;
        }
    }
    return(send_drfp(p, dh, DRFP_CODE_WRITER, seq, result, len, NULL));
}

static int recv_drfp_seek(LINK *p, DECI2_HDR *dh, word *args, int arglen)
{
    word seq, off, base, result, pos;
    long loff;
    int handle, fd;

    if(arglen != sizeof(word) * 4)
        return(-1);
    seq = ntoh_word(*args++);
    handle = ntoh_word(*args++);
    off = ntoh_word(*args++);
#if defined(__alpha__)
// sizeof(long)==8
    if(loff = off, off & (1 << 31))
        loff = (~0L & ~0xffffffffL) | off;
#else
// sizeof(long)==4
    loff = off;
#endif
#if defined(DEBUG)
    printf("SEEK   seq=%x fd=%x off=%x base=%x\n",
        seq, handle, off, ntoh_word(*args));
#endif

    base = drfp_base(ntoh_word(*args++));
    if(0 > (fd = handle_to_fd(p, handle)))
        result = drfp_err(EBADF);
    else
        result = ((word)-1 == (pos = lseek(fd, loff, base)))?
            drfp_err(errno): 0;
    return(send_drfp(p, dh, DRFP_CODE_SEEKR, seq, result, pos, NULL));
}

static int recv_drfp(LINK *p, DECI2_HDR *dh)
{
    int len;
    word *args;

    len = ntoh_half(dh->length) - sizeof(*dh);
    args = (word *)(dh + 1);
    if(0 > (len -= sizeof(*args)))
        return(-1);
    switch(ntoh_word(*args++))
    {
    case DRFP_CODE_OPEN:
        ++p->open_count;
        return(recv_drfp_open(p, dh, args, len));
    case DRFP_CODE_CLOSE:
        ++p->close_count;
        return(recv_drfp_close(p, dh, args, len));
    case DRFP_CODE_READ:
        ++p->read_count;
        return(recv_drfp_read(p, dh, args, len));
    case DRFP_CODE_WRITE:
        ++p->write_count;
        return(recv_drfp_write(p, dh, args, len));
    case DRFP_CODE_SEEK:
        ++p->seek_count;
        return(recv_drfp_seek(p, dh, args, len));
    default:
        printf("Default recv_drfp");
        break;
    }
    return(-1);
}

static int recv_done(LINK *p)
{
    recv_drfp(p, (DECI2_HDR *)p->rbuf.buf);
    return(0);
}

static int send_done(LINK *p)
{
    p->flag |= LF_RCVENB;
    return(0);
}

static int receive_link(LINK *p)
{
    LBUF *rb = &p->rbuf;
    int r, n;

    if(0 < (n = sizeof(u_short) - rb->len)){
//      if(0 > (r = _read(p->s, rb->ptr, n)))
        if(0 > (r = recv(p->s, rb->ptr,n,0)))
            return(msg("!read"));
        else if(r == 0)
            return(-1);
        else{
#if 0
            dump_byte("R ", rb->ptr, r);
#endif
            rb->ptr += r, rb->len += r;
        }
        if(rb->len < sizeof(u_short))
            return(0);
    }
    if(0 < (n = *(u_short *)rb->buf - rb->len)){
//      if(0 > (r = _read(p->s, rb->ptr, n)))
        if (0 > (r = recv(p->s, rb->ptr, n, 0)))
            return(msg("!read"));
        else{
#if 0
            dump_byte("R ", rb->ptr, r);
#endif
            rb->ptr += r, rb->len += r;
        }
    }
    if(*(u_short *)rb->buf <= rb->len){
        recv_done(p);
        rb->ptr = rb->buf, rb->len = 0;
    }
    return(0);
}

static void usage(int f_true)
{
    if(f_true)
    {
        printf("Usage: %s [-p <port>]\n", program_name);
        exit(1);
    }
}


unsigned int ThreadRFSV(LPVOID lpvContext)
{  
    char szChar[16] = "ThreadRFSV";
    RFSVMain(szChar); 
    return 1;
}


int RFSVMain(char *szChar) 
{
    char *bp, *port_name = DEFAULT_PORT_NAME;
    struct sockaddr_in lsin;
    fd_set rfds, wfds;
    struct timeval tv;
    int ls, r;
    LINK *p, *q;
    int err;
    int keyread;

    wVersionRequestedRFSV = MAKEWORD( 2, 2 ); 

    err = WSAStartup( wVersionRequestedRFSV, &wsaDataRFSV );

    if ( LOBYTE( wsaDataRFSV.wVersion ) != 2 || HIBYTE( wsaDataRFSV.wVersion ) != 2 ) 
    {
/* Tell the user that we could not find a usable */
/* WinSock DLL.                                  */    
                            
            printf("no usuable version on winsock dll found\n");

            WSACleanup( );
            return 0; 
    }       
    printf("File Server Copyright(C) Sony Computer Entertainment Inc (SCEI)\n");
    printf("WinSock Version converted from Linux by Jeb, Silicon Dreams Studio Ltd\n");

    program_name = (NULL != (bp = strrchr(szChar, '\\')))? bp + 1: szChar;
    printf("%s v0.60\n", program_name);

    if(0 > scan_addr(port_name, &lsin))
        exit(1);
    if(lsin.sin_addr.s_addr != INADDR_ANY)
        usage(1);
    if(0 > (ls = listen_net(&lsin)))
        exit(1);
    
    printf("listen port %d\n", ntohs(lsin.sin_port));

    SetEvent(ghThreadEvent);
loop:
    FD_ZERO(&rfds);
    FD_ZERO(&wfds);
    FD_SET(ls, &rfds);
    for(p = links.head; p != NULL; p = p->forw)
    {
        if(p->flag & LF_RCVENB)
            FD_SET(p->s, &rfds);
        if(p->flag & LF_SNDENB)
            FD_SET(p->s, &wfds);
    }
    tv.tv_sec = 1, tv.tv_usec = 0;
    if(0 > (r = select(OPEN_MAX, &rfds, &wfds, NULL, &tv)))
    {
        msg("!select");
        exit(1);
    }
    for(p = links.head; p != NULL; p = q)
    {
        q = p->forw;
        if(FD_ISSET(p->s, &rfds))
            if(receive_link(p))
            {
                close_link(p);
                continue;
            }
        if(FD_ISSET(p->s, &wfds))
        {
//          if(0 > (r = write(p->s, p->sbuf.ptr, p->sbuf.len))){
            if(0 > (r = send(p->s, p->sbuf.ptr, p->sbuf.len,0)))
            {
                msg("!write");
                close_link(p);
                continue;
            }
            else
            {
#if 0
                dump_byte("S ", p->sbuf.ptr, r);
#endif
                p->sbuf.ptr += r;
                if(0 >= (p->sbuf.len -= r)){
                    p->sbuf.ptr = p->sbuf.buf;
                    p->sbuf.len = 0;
                    p->flag &= ~LF_SNDENB;
                    send_done(p);
                }
            }
        }
    }
    if(FD_ISSET(ls, &rfds))
        accept_net(ls);

    if (_kbhit())
    {
        keyread=_getch();
        keyread = toupper(keyread);
        if (keyread=='Q')
        {
            goto quitit;
        }
    }
    
    if (gbShutdown)
        goto quitit;

    goto loop;
quitit:
    printf("QUITTING. Goodbye.\n");
    gbShutdown = false;
    
//  closesocket(p->s);
    WSACleanup( );
    return(0);
}

void ThreadShutdown()
{
    gbShutdown = true;
}

