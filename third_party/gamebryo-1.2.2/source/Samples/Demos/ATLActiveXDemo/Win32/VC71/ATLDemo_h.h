

/* this ALWAYS GENERATED file contains the definitions for the interfaces */


 /* File created by MIDL compiler version 6.00.0366 */
/* at Fri Jun 17 19:42:32 2005
 */
/* Compiler settings for \Gb1.2.2rc2\Gamebryo 1.2.2 Win32 Src Build\Samples\Demos\ATLActiveXDemo\Win32\ATLDemo.idl:
    Oicf, W1, Zp8, env=Win32 (32b run)
    protocol : dce , ms_ext, c_ext, robust
    error checks: allocation ref bounds_check enum stub_data 
    VC __declspec() decoration level: 
         __declspec(uuid()), __declspec(selectany), __declspec(novtable)
         DECLSPEC_UUID(), MIDL_INTERFACE()
*/
//@@MIDL_FILE_HEADING(  )

#pragma warning( disable: 4049 )  /* more than 64k source lines */


/* verify that the <rpcndr.h> version is high enough to compile this file*/
#ifndef __REQUIRED_RPCNDR_H_VERSION__
#define __REQUIRED_RPCNDR_H_VERSION__ 475
#endif

#include "rpc.h"
#include "rpcndr.h"

#ifndef __RPCNDR_H_VERSION__
#error this stub requires an updated version of <rpcndr.h>
#endif // __RPCNDR_H_VERSION__

#ifndef COM_NO_WINDOWS_H
#include "windows.h"
#include "ole2.h"
#endif /*COM_NO_WINDOWS_H*/

#ifndef __ATLDemo_h_h__
#define __ATLDemo_h_h__

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

/* Forward Declarations */ 

#ifndef __IATLCtrl_FWD_DEFINED__
#define __IATLCtrl_FWD_DEFINED__
typedef interface IATLCtrl IATLCtrl;
#endif 	/* __IATLCtrl_FWD_DEFINED__ */


#ifndef __ATLCtrl_FWD_DEFINED__
#define __ATLCtrl_FWD_DEFINED__

#ifdef __cplusplus
typedef class ATLCtrl ATLCtrl;
#else
typedef struct ATLCtrl ATLCtrl;
#endif /* __cplusplus */

#endif 	/* __ATLCtrl_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"
#include "ocidl.h"

#ifdef __cplusplus
extern "C"{
#endif 

void * __RPC_USER MIDL_user_allocate(size_t);
void __RPC_USER MIDL_user_free( void * ); 

#ifndef __IATLCtrl_INTERFACE_DEFINED__
#define __IATLCtrl_INTERFACE_DEFINED__

/* interface IATLCtrl */
/* [unique][helpstring][dual][uuid][object] */ 


EXTERN_C const IID IID_IATLCtrl;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("E89FA830-599A-11D4-B998-0050BF069222")
    IATLCtrl : public IDispatch
    {
    public:
    };
    
#else 	/* C style interface */

    typedef struct IATLCtrlVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IATLCtrl * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IATLCtrl * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IATLCtrl * This);
        
        HRESULT ( STDMETHODCALLTYPE *GetTypeInfoCount )( 
            IATLCtrl * This,
            /* [out] */ UINT *pctinfo);
        
        HRESULT ( STDMETHODCALLTYPE *GetTypeInfo )( 
            IATLCtrl * This,
            /* [in] */ UINT iTInfo,
            /* [in] */ LCID lcid,
            /* [out] */ ITypeInfo **ppTInfo);
        
        HRESULT ( STDMETHODCALLTYPE *GetIDsOfNames )( 
            IATLCtrl * This,
            /* [in] */ REFIID riid,
            /* [size_is][in] */ LPOLESTR *rgszNames,
            /* [in] */ UINT cNames,
            /* [in] */ LCID lcid,
            /* [size_is][out] */ DISPID *rgDispId);
        
        /* [local] */ HRESULT ( STDMETHODCALLTYPE *Invoke )( 
            IATLCtrl * This,
            /* [in] */ DISPID dispIdMember,
            /* [in] */ REFIID riid,
            /* [in] */ LCID lcid,
            /* [in] */ WORD wFlags,
            /* [out][in] */ DISPPARAMS *pDispParams,
            /* [out] */ VARIANT *pVarResult,
            /* [out] */ EXCEPINFO *pExcepInfo,
            /* [out] */ UINT *puArgErr);
        
        END_INTERFACE
    } IATLCtrlVtbl;

    interface IATLCtrl
    {
        CONST_VTBL struct IATLCtrlVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IATLCtrl_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define IATLCtrl_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define IATLCtrl_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define IATLCtrl_GetTypeInfoCount(This,pctinfo)	\
    (This)->lpVtbl -> GetTypeInfoCount(This,pctinfo)

#define IATLCtrl_GetTypeInfo(This,iTInfo,lcid,ppTInfo)	\
    (This)->lpVtbl -> GetTypeInfo(This,iTInfo,lcid,ppTInfo)

#define IATLCtrl_GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)	\
    (This)->lpVtbl -> GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)

#define IATLCtrl_Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)	\
    (This)->lpVtbl -> Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)


#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IATLCtrl_INTERFACE_DEFINED__ */



#ifndef __ATLDEMOLib_LIBRARY_DEFINED__
#define __ATLDEMOLib_LIBRARY_DEFINED__

/* library ATLDEMOLib */
/* [helpstring][version][uuid] */ 


EXTERN_C const IID LIBID_ATLDEMOLib;

EXTERN_C const CLSID CLSID_ATLCtrl;

#ifdef __cplusplus

class DECLSPEC_UUID("E89FA831-599A-11D4-B998-0050BF069222")
ATLCtrl;
#endif
#endif /* __ATLDEMOLib_LIBRARY_DEFINED__ */

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif


