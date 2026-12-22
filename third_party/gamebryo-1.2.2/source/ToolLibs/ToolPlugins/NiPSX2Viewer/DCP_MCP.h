/* SCEI CONFIDENTIAL
 "PlayStation 2" Artist Tool Sound Previewer Release 1.0
 */
/*
 *  Copyright (C) 2000 Sony Computer Entertainment Inc.
 *  All Right Reserved
 */

#ifndef __DCP_MCP_h__
#define __DCP_MCP_h__

/*  DebugStation Monitor Control Protocol */

#ifdef __cplusplus
extern "C" {
#endif

#include    "DCP.h"

#ifdef  macintosh
#pragma options align=mac68k
#endif  /*macintosh*/

#define MCP_CODE_HELLO      0x0001
#define MCP_CODE_HELLOR     0x0002
#define MCP_CODE_EXEC       0x0003
#define MCP_CODE_EXECR      0x0004
#define MCP_CODE_RESET      0x0005
#define MCP_CODE_RESETR     0x0006
#define MCP_CODE_KILL       0x0007
#define MCP_CODE_KILLR      0x0008

#define MCP_TYPE_IOP        0x0001
#define MCP_TYPE_EE         0x0002

#define MCP_EXEC_MAX_ARGC   32


typedef struct {
    UInt16      type;
    UInt16      argc;
    UInt32      size;
    char        filename[1];
} mcp_exec;

typedef struct {
    UInt32      ident;
} mcp_hellor;

typedef struct {
    UInt16      result;
    UInt16      reserved;
} mcp_result;

typedef mcp_result  mcp_execr;
typedef mcp_result  mcp_resetr;

typedef struct {
    DCP_HDR     h;
    union {
/*      mcp_hello   hello;          */
        mcp_exec    exec;
/*      mcp_reset   reset;          */
        mcp_hellor  hellor;
        mcp_execr   execr;
        mcp_resetr  resetr;
        mcp_result  result;
    } d;
} MCP_PACKET;


/* Error code */
#define MCP_ERR_OK                0
#define MCP_ERR_ALREADY_EXECUTING 1
#define MCP_ERR_CANNOT_LOAD_EE    2
#define MCP_ERR_CANNOT_LOAD_IOP   3
#define MCP_ERR_UNKNOWN_TARGET    4
#define MCP_ERR_NO_PROGRAM        5
#define MCP_ERR_BUSY              6

#ifdef  macintosh
#pragma options align=reset
#endif  /*macintosh*/


/* GCC only? */
inline size_t dcp_len(const void *p) { return sizeof(DCP_HDR) + ((const DCP_HDR *)p)->length; }


#ifdef __cplusplus
}   /* extern "C" */
#endif

#endif  /*__DCP_MCP_h__*/
