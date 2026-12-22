// This code has been adapted/modified from the original source.
// The original copyrights follow:  

/* SCEI CONFIDENTIAL
 "PlayStation 2" Artist Tool Client Release 1.0
 */
/*
 *  Copyright (C) 2000 Sony Computer Entertainment Inc.
 *  All Right Reserved
 */
/* 
 * WinSock version Coded by Jeb, Silicon Dreams Studio Ltd July 2000    
*/

#include <assert.h>
#include <stdio.h>
#include <process.h>

#include "stdafx.h"
#include "direct.h"
#include "stdio.h"
#include "stdlib.h"
#include "sys/types.h"
#include "windows.h"
#include "wtypes.h"
#include "windef.h"
#include "Winsock.h"
#include "dcp_mcp.h"

typedef struct
{
    UInt16 code;
    UInt16 reserved;
    UInt32 length;
} hellopack;

typedef struct
{
    UInt16 code;
    UInt16 reserved;
    UInt32 length;
    UInt32 ident;
} hellorpack;

typedef struct
{
    UInt16 code;
    UInt16 reserved;
    UInt32 length;
    UInt16 type;
    UInt16 argc;
    UInt32 size;
    char filename[400];

}exepack;

typedef struct
{
    UInt16 code;
    UInt16 resv1;
    UInt32 length;
    UInt32 result;
    UInt16 resv2;
} exeret;

typedef struct
{
    UInt16 unknown1;
    UInt16 unknown2;
    UInt16 unknown3;
}   exehdret;

typedef struct
{
    UInt16 code;
    UInt16 resv1;
    UInt32 length;
    UInt16 result;
    UInt16 resv2;
} resetreply;

hellopack HelloPacket;
hellorpack HelloReply;
exepack ExePacket;
exeret ExeReturn;
exehdret ExeHDReturn;
exehdret ExeBDReturn;
resetreply ResetReply;

char commandstring[1000];
char filebuffer[1024];
char filename[1024];

WORD wVersionRequested;
WSADATA wsaData;
char server_hostip [BUFSIZ];

UInt16 GlobalType=MCP_TYPE_EE;

//---------------------------------------------------------------------------
int CheckSocket(int s)
{
    // Added this function to prevent infinite blocking
    // caused by recv calls when connection is broken and
    // data expected never comes...

    FD_SET  SelectSocket;   
    TIMEVAL Timeout = {3,0};    // Time out after 3 seconds

    FD_ZERO (&SelectSocket);
    FD_SET (s,&SelectSocket);

    if (select (0, &SelectSocket, NULL, NULL, &Timeout) < 1) 
        return false; 

    return true;
}
//---------------------------------------------------------------------------
int makesilentsocket (char *servhost, char *target_hostip)
{
    int s;
    struct sockaddr_in sin;
    unsigned long addr;
    int i;
    unsigned short portnumber;

    // server host
    strcpy (server_hostip, servhost);
    if ((s = socket (AF_INET, SOCK_STREAM, 0)) < 0) 
    {
        return -1;
    }

    portnumber=DCP_PORT_MONITOR;

    sin.sin_family = AF_INET;
    sin.sin_port = htons(portnumber);
    for (i=0;i<8;i++)
    {
        sin.sin_zero[i] = 0;
    }

    if ((addr = inet_addr (target_hostip)) == -1) 
    {
        return -1;
    }
    else
    {
        sin.sin_addr.s_addr = addr;

        if (connect (s, (struct sockaddr *) &sin, sizeof (sin)) < 0)
        {
            return -1;
        }
    }
    return s;
}
//---------------------------------------------------------------------------
int makesocket (char *servhost, char *target_hostip)
{
    int s;
    struct sockaddr_in sin;
    unsigned long addr;
    int i;
    unsigned short portnumber;

    // server host
    strcpy (server_hostip, servhost);
    printf ("  File server host IP address = [%s]\n", server_hostip);

    printf ("  DebuggingStation IP address = [%s]\n", target_hostip);
    // socket making
    if ((s = socket (AF_INET, SOCK_STREAM, 0)) < 0) 
    {
        perror ("client: socket");
        return -1;
    }

    portnumber=DCP_PORT_MONITOR;

    sin.sin_family = AF_INET;
    sin.sin_port = htons(portnumber);
    for (i=0;i<8;i++)
    {
        sin.sin_zero[i] = 0;
    }

    if ((addr = inet_addr (target_hostip)) == -1) 
    {
        fprintf (stderr, "%s: cannot resolve IP address.\n", target_hostip);
        return -1;
    }
    else
    {
        sin.sin_addr.s_addr = addr;

        if (connect (s, (struct sockaddr *) &sin, sizeof (sin)) < 0)
        {
            perror ("client: connect");
            printf("error %d port %d\n",WSAGetLastError (),portnumber);
            return -1;
        }
        else
        {
             printf ("Network connection is established port %d\n",portnumber);
        }
    }
    return s;
}
//---------------------------------------------------------------------------
int silenthello(int s)
{
    long packret;
    
    HelloPacket.code=MCP_CODE_HELLO;
    HelloPacket.reserved=0;
    HelloPacket.length=0;

    packret=send(s,(char *)&HelloPacket,sizeof(hellopack),0);
    
    if (CheckSocket(s) == false)
        return false;

    packret=recv(s,(char *)&HelloReply,sizeof(hellorpack),0);

    return true;
}
//---------------------------------------------------------------------------
int commandexec_sendonly(int s,char *filename, const char* pcLocalIP)
{
    long packret;
    long bodysize;
    long namelen;
    char *sptr, *p;
    int     paramct = 0;


    sptr=filename;
    while (*sptr==' ')
    {
        sptr++;
    }

    ExePacket.code=MCP_CODE_EXEC;
    ExePacket.argc=0;
    ExePacket.length=8;
    ExePacket.type=GlobalType;

    namelen=sprintf(ExePacket.filename, "atfile:%s,%s\0\0", pcLocalIP, sptr);

    ExePacket.size=namelen+1;
    ExePacket.length+=namelen+1;

   // replace spaces with nulls
    p = ExePacket.filename;
    while (*p != 0)
    {
        if ( (*p) == ' ' )
        {
            *p = 0;
            paramct++;
        }
        if (*p=='.')
        {
            if (strnicmp((p+1),"elf",3)==0)
            {
                ExePacket.type=MCP_TYPE_EE; 
            }
            else
            {
                if (strnicmp((p+1),"irx",3)==0)
                {
                    ExePacket.type=MCP_TYPE_IOP;    
                }
            }
        }
        p++;
    }

    ExePacket.argc = paramct + 1;

    packret=send(s,(char *)&ExePacket,8,0);

    bodysize=send(s,(char *)&ExePacket.type,ExePacket.length,0);

    if (CheckSocket(s) == false)
    {
        return false;
    }
    packret=recv(s,(char *)&ExeReturn,sizeof(ExeReturn),0);
    
    // Possible Errors
    //      MCP_ERR_ALREADY_EXECUTING
    //      MCP_ERR_CANNOT_LOAD_EE
    //      MCP_ERR_CANNOT_LOAD_IOP
    //      MCP_ERR_UNKNOWN_TARGET
    //      MCP_ERR_NO_PROGRAM
    //      MCP_ERR_BUSY

    return ExeReturn.result;
}
//---------------------------------------------------------------------------
int DbgStCmd(const char* pcLocalIP, const char* pcDebugIP, int iCmd,
    bool bWaitForReply, int iArgc, const char** ppArgv)
{
    // Deals with these command codes
    //      MCP_CODE_HELLO 1
    //      MCP_CODE_EXEC  3
    //      MCP_CODE_RESET 5 
    int err;
    int s;
    int iResult = -1;
    
    // Winsock initialisation
    wVersionRequested = MAKEWORD( 2, 2 ); 

    err = WSAStartup( wVersionRequested, &wsaData );
    if ( err != 0 ) 
    {
        // Tell the user that we could not find a usable 
        // WinSock DLL.                                   
        printf("No usuable WinSock DLL detected\n");
        return iResult;
    } 

    wVersionRequested = MAKEWORD( 2, 2 ); 

    err = WSAStartup( wVersionRequested, &wsaData );
    if ( err != 0 ) 
    {
        // Tell the user that we could not find a usable 
        // WinSock DLL.                                   
         printf("ERROR: Couldn't find a usuable WinSock DLL\n");
         return iResult;
    } 
    // Confirm that the WinSock DLL supports 2.2.
    // Note that if the DLL supports versions greater    
    // than 2.2 in addition to 2.2, it will still return 
    // 2.2 in wVersion since that is the version we      
    // requested.                                         
    if ( LOBYTE( wsaData.wVersion ) != 2 || HIBYTE( wsaData.wVersion ) != 2 )
    {
        // Tell the user that we could not find a usable 
        // WinSock DLL.                                      
        printf("ERROR: Couldn't find a usuable WinSock DLL\n");

        WSACleanup( );
        return iResult; 
    }       

    s = makesocket((char*) pcLocalIP, (char *) pcDebugIP);
    if (s>=0)
    {
        switch( iCmd )
        {
            case MCP_CODE_HELLO:
            {
                GlobalType=MCP_TYPE_EE;
            
                long packret;
            
                HelloPacket.code=MCP_CODE_HELLO;
                HelloPacket.reserved=0;
                HelloPacket.length=0;

                packret=send(s,(char *)&HelloPacket,sizeof(hellopack),0);
                
                packret=recv(s,(char *)&HelloReply,sizeof(hellorpack),0);

                int iPackSize = sizeof(hellorpack);
                if (packret == iPackSize && HelloReply.code == MCP_CODE_HELLOR)
                    iResult = 0;
                closesocket(s);
                break;
            }
            case MCP_CODE_EXEC:
            {
                GlobalType=MCP_TYPE_EE;

                if (silenthello(s)==false)
                    break;

                closesocket(s);
                s=-1;

                char mycmd[256];

                assert(iArgc > 1);
                strcpy(mycmd, "exec");
                int iCnt = 0;
                for (iCnt = 0; iCnt < iArgc; iCnt++)
                {
                    char szBuf[80];
                    sprintf(szBuf," %s",ppArgv[iCnt]);
                    strcat(mycmd,szBuf);
                }

                
                if (strnicmp(mycmd,"EXEC",4)==0)
                {
                    if (s == -1)
                    {
                        s = makesilentsocket((char*) pcLocalIP,
                            (char*) pcDebugIP);
                        if (s < 0)
                        {
                            printf("connection error\n");
                            goto bailoutx;
                        }
                    }
                    iResult = commandexec_sendonly(s, mycmd + 4, pcLocalIP);
                    closesocket(s);
                    s=-1;
                }

                if (strnicmp(commandstring,"QUIT",4)==0)
                {
bailoutx:                   
                    printf("QUITTING. GoodBye\n");
                }

                closesocket(s);

                break;
            }
            case MCP_CODE_RESET:
            {
                GlobalType=MCP_TYPE_EE;                 
                long packret;
                HelloPacket.code=MCP_CODE_RESET;
                HelloPacket.reserved=0;
                HelloPacket.length=0;   
                packret=send(s,(char *)&HelloPacket,sizeof(hellopack),0);
                if (bWaitForReply)
                    packret=recv(s,(char *)&ResetReply,sizeof(resetreply),0);
                closesocket(s);             
                int iPackSize = sizeof(resetreply);
                if (packret == iPackSize && ResetReply.code == MCP_CODE_RESETR)
                    iResult = 0;
                break;
            }
        }

    }
    else
    {
        iResult = -2; // No Connection
        printf("exiting\n");
    }
     // clean up before quitting
    WSACleanup( );

    return iResult;
}
//---------------------------------------------------------------------------
