// NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION
//
// This software is supplied under the terms of a license agreement or
// nondisclosure agreement with Numerical Design Limited and may not
// be copied or disclosed except in accordance with the terms of that
// agreement.
//
//      Copyright (c) 1996-2005 Numerical Design Limited.
//      All Rights Reserved.
//
// Numerical Design Limited, Chapel Hill, North Carolina 27514
// http://www.ndl.com

#include "max.h"
#include "istdplug.h"
#include "iparamm.h"
#include "iparamb2.h"
#include "simpobj.h"
#include "simpmod.h"
#include "shaders.h"
// Reinclude assert header to override assert definition from MAX headers
// (which asserts even in Release mode).
#ifdef NI_OLD_STYLE_HEADERS
#include "assert.h"
#else
#include "cassert"
#endif

#ifndef __MAX3__
#define __MAX3__

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

class PickTarget;

class MorphObject: public GeomObject {             
        
        RefResult NotifyRefChanged( Interval changeInt, 
            RefTargetHandle hTarget, 
           PartID& partID, RefMessage message);
                
    public:
        MorphControl *morphCont;
        int sel;

        static IObjParam *ip;
        static HWND hParams1;
        static HWND hParams2;
        static PickTarget pickCB;
        static int addTargMethod;
        static MorphObject *editOb;
        static BOOL creating;

        MorphObject(BOOL loading=FALSE);
        ~MorphObject();
        void SetupTargetList();
        int AddTargMethod();
        void SetTargMethod(int m);
        void AddNewTarget(INode *node,TimeValue t,int m);

        // From BaseObject
        CreateMouseCallBack* GetCreateMouseCallBack();      
        TCHAR *GetObjectName();

        // From Object      
        void InitNodeName(TSTR& s);
        Interval ObjectValidity(TimeValue t);
        int CanConvertToType(Class_ID obtype);
        Object* ConvertToType(TimeValue t, Class_ID obtype);
        BOOL PolygonCount(TimeValue t, int& numFaces, int& numVerts);
        ObjectState Eval(TimeValue time);
        int NumPipeBranches();
        Object *GetPipeBranch(int i);
        BOOL HasUVW() {return morphCont->HasUVW();}
        void SetGenUVW(BOOL sw) {morphCont->SetGenUVW(sw);}

        // From GeomObject      
        // for rendering, also for deformation
        ObjectHandle CreateTriObjRep(TimeValue t);  
        int IntersectRay(TimeValue t, Ray& r, float& at) {return 0;}

        // Animatable methods
        Class_ID ClassID() {return Class_ID(MORPHOBJ_CLASS_ID,0);}  
        void GetClassName(TSTR& s);
        void DeleteThis() {delete this;}                
        void BeginEditParams(IObjParam *ip, ULONG flags,Animatable *prev);
        void EndEditParams(IObjParam *ip, ULONG flags,Animatable *next);
        BOOL AssignController(Animatable *control,int subAnim);

        int NumSubs();
        Animatable* SubAnim(int i);
        TSTR SubAnimName(int i);

        // From ref
        RefTargetHandle Clone(RemapDir& remap);
        int NumRefs() {return 1;}
        RefTargetHandle GetReference(int i) {return morphCont;}
        void SetReference(int i, RefTargetHandle rtarg) 
                    {morphCont = (MorphControl*)rtarg;}
    };              

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#define MAPACTIVE(i) ((*maps)[i].IsActive())

class TexmapSlot {
    public:
        float amount;
        Control *amtCtrl;  // ref to controller
        Texmap  *map;       // ref to map
        BOOL    mapOn;
        TSTR    name;

        TexmapSlot();
        RGBA Eval(ShadeContext& sc) { 
            return amount * map->EvalColor(sc); 
            }
        float EvalMono(ShadeContext& sc) { 
            return amount * map->EvalMono(sc); 
            }
        float LerpEvalMono(ShadeContext& sc, float v) {
            if( amount<0.0f ){
                float b = 1.0f + amount;
                if ( b < 0.0f ) b = 0.0f;
                return -amount * (1.0f - map->EvalMono(sc)) + b*v; 
            } else {
                float b = 1.0f - amount;
                if ( b < 0.0f ) b = 0.0f;
                return amount * map->EvalMono(sc) + b*v; 
            }
//          float b = 1.0f - (amount<0.0f ? -amount : amount);
//          if ( b < 0.0f ) b = 0.0f;
//          return amount * map->EvalMono(sc) + b*v; 
        }
        Point3 EvalNormalPerturb(ShadeContext &sc) {
            return amount * map->EvalNormalPerturb(sc); 
            }
        BOOL IsActive() { return (map&&mapOn&&(amtCtrl||amount!=0.0f)); }
        void Update(TimeValue t, Interval &ivalid);             
        float GetAmount(TimeValue t);
};


class Texmaps: public TexmapContainer {
    public:  
        MtlBase *client;
        TexmapSlot txmap[32];
        BOOL loadingOld;

        Texmaps();
        Texmaps(MtlBase *mb);
        void SetClientPtr(MtlBase *mb) { client = mb; }
        TexmapSlot& operator[](int i) { return txmap[i]; }

        Class_ID ClassID();

        void DeleteThis();
        RefTargetHandle Clone(RemapDir &remap = NoRemap()); 
        RefResult NotifyRefChanged( Interval changeInt, 
            RefTargetHandle hTarget, 
           PartID& partID, RefMessage message );

        void RescaleWorldUnits(float f);

        BOOL AssignController(Animatable *control,int subAnim) {
            ReplaceReference(SubNumToRefNum(subAnim),
                (ReferenceTarget *)control);
            return TRUE;
            }

        int NumSubs();
        Animatable* SubAnim(int i);
        TSTR SubAnimName(int i);
        int SubNumToRefNum(int subNum) {return subNum; }
        BOOL InvisibleProperty() { return TRUE; }  // m
        
//      int NumRefs() { return STD2_NMAX_TEXMAPS*2; }
        int NumRefs();
        RefTargetHandle GetReference(int i);
        void SetReference(int i, RefTargetHandle rtarg);

        // IO
        IOResult Save(ISave *isave);
        IOResult Load(ILoad *iload);

        void SetName( long i, TSTR& nm ){txmap[i].name = nm; } 
        TSTR& GetName( long i ){return txmap[i].name; } 
        SvGraphNodeReference SvTraverseAnimGraph(IGraphObjectManager *gom, 
            Animatable *owner, int id, DWORD flags);
    };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

enum { path_percent, path_path, path_follow, path_bank, path_bank_amount, 
       path_smoothness, 
       path_allow_upsidedown, path_constant_vel, path_axis, 
       path_axis_flip, };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

#define BIPBODY_CONTROL_CLASS_ID  Class_ID(0x9156,0) 
#define BIPSLAVE_CONTROL_CLASS_ID Class_ID(0x9154,0)
#define FOOTPRINT_CLASS_ID Class_ID(0x3011,0)

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

#define LOD_CONTROL_CLASS_ID    Class_ID(0xbbe961a8,0xa0ee7b7f)

class LODCtrl : public StdControl {
    public:
        float min, max, bmin, bmax;
        WORD grpID;
        int order;
        BOOL viewport, highest;

        LODCtrl();

        // Animatable methods       
        void DeleteThis() {delete this;}        
        int IsKeyable() {return 0;}     
        Class_ID ClassID() {return LOD_CONTROL_CLASS_ID;} 
        SClass_ID SuperClassID() {return CTRL_FLOAT_CLASS_ID;}
        void GetClassName(TSTR& s);
        BOOL CanCopyAnim() {return FALSE;}
        BOOL CanMakeUnique() {return FALSE;}        

        // Reference methods
        RefResult NotifyRefChanged(Interval, RefTargetHandle, 
            PartID&, RefMessage) {return REF_SUCCEED;}
        IOResult Save(ISave *isave);
        IOResult Load(ILoad *iload);
        RefTargetHandle Clone(RemapDir &remap = NoRemap());

        // Control methods              
        void Copy(Control *from) {}
        BOOL IsLeaf() {return TRUE;}
        void CommitValue(TimeValue t) {}
        void RestoreValue(TimeValue t) {}
        BOOL IsReplaceable() {return FALSE;}
        BOOL CanInstanceController() {return FALSE;}

        // StdControl methods
        void GetValueLocalTime(TimeValue t, void *val, Interval &valid, 
            GetSetMethod method=CTRL_ABSOLUTE)
            {*((float*)val) = 1.0f;}
        void SetValueLocalTime(TimeValue t, void *val, int commit, 
            GetSetMethod method) {}
        void Extrapolate(Interval range,TimeValue t,void *val,
            Interval &valid,int type)
            {*((float*)val) = 1.0f;}
        void *CreateTempValue() {return new float;}
        void DeleteTempValue(void *val) {delete (float*)val;}
        void ApplyValue(void *val, void *delta) 
        {*((float*)val) += *((float*)delta);}
        void MultiplyValue(void *val, float m) {*((float*)val) *= m;}

        float EvalVisibility(TimeValue t,View &view,Box3 pbox,
            Interval &valid);
        BOOL VisibleInViewports();
    };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

static Class_ID mixClassID(MIX_CLASS_ID,0);

#define MIX_NSUBTEX 3    // number of texture map slots
#define MIX_NCOLS 2      // number of color swatches

class MixDlgProc;

class Mix: public MultiTex { 
    public:
    static ParamDlg* texoutDlg;
    static MixDlgProc *paramDlg;
    Color col[MIX_NCOLS];
    IParamBlock2 *pblock;   // ref #0
    Texmap* subTex[MIX_NSUBTEX];  // 3 More refs
    BOOL mapOn[MIX_NSUBTEX];
    TextureOutput *texout; // ref #4
    Interval ivalid;
    float mix;
    BOOL useCurve;
    float crvA;
    float crvB;
    BOOL rollScroll;
    public:
        BOOL Param1;
        Mix();
        ParamDlg* CreateParamDlg(HWND hwMtlEdit, IMtlParams *imp);
        void Update(TimeValue t, Interval& valid);
        void Init();
        void Reset();
        Interval Validity(TimeValue t) 
        { Interval v; Update(t,v); return ivalid; }

        void SetOutputLevel(TimeValue t, float v) 
        {texout->SetOutputLevel(t,v); }
        void SetColor(int i, Color c, TimeValue t);
        void SetMix(float f, TimeValue t);
        void SetCrvA(float f, TimeValue t);
        void SetCrvB(float f, TimeValue t);
        void NotifyChanged();
        void SwapInputs(); 
        void EnableStuff();

        float mixCurve(float x);

        // Evaluate the color of map for the context.
        AColor EvalColor(ShadeContext& sc);
        float EvalMono(ShadeContext& sc);
        AColor EvalFunction(ShadeContext& sc, float u, float v, 
            float du, float dv);

        // For Bump mapping, need a perturbation to apply to a normal.
        // Leave it up to the Texmap to determine how to do this.
        Point3 EvalNormalPerturb(ShadeContext& sc);

        // Methods to access texture maps of material
        int NumSubTexmaps() { return MIX_NSUBTEX; }
        Texmap* GetSubTexmap(int i) { return subTex[i]; }
        void SetSubTexmap(int i, Texmap *m);
        TSTR GetSubTexmapSlotName(int i);

        Class_ID ClassID() {    return mixClassID; }
        SClass_ID SuperClassID() { return TEXMAP_CLASS_ID; }
        void GetClassName(TSTR& s);
        void DeleteThis() { delete this; }  

        int NumSubs() { return 2+MIX_NSUBTEX; }  
        Animatable* SubAnim(int i);
        TSTR SubAnimName(int i);
        int SubNumToRefNum(int subNum) { return subNum; }

        // From ref
        int NumRefs() { return 2+MIX_NSUBTEX; }
        RefTargetHandle GetReference(int i);
        void SetReference(int i, RefTargetHandle rtarg);

        RefTargetHandle Clone(RemapDir &remap = NoRemap());
        RefResult NotifyRefChanged( Interval changeInt, 
            RefTargetHandle hTarget, 
           PartID& partID, RefMessage message );

        // IO
//      BOOL loadOnChecks;
        IOResult Save(ISave *isave);
        IOResult Load(ILoad *iload);

// JBW: direct ParamBlock access is added
        int NumParamBlocks() { return 1; }                  
        IParamBlock2* GetParamBlock(int i) { return pblock; } 
        IParamBlock2* GetParamBlockByID(BlockID id) 
        { return (pblock->ID() == id) ? pblock : NULL; } 
        BOOL SetDlgThing(ParamDlg* dlg);


    };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

static Class_ID compClassID(COMPOSITE_CLASS_ID,0);

class Composite;

#define COMP_NDLG 6

class CompositeDlg: public ParamDlg {
    public:
        HWND hwmedit;       // window handle of the materials editor dialog
        IMtlParams *ip;
        Composite *theTex;   
        HWND hPanel;        // Rollup pane      
        HWND hScroll;
        BOOL valid;
        ICustButton *iBut[COMP_NDLG];
        TexDADMgr dadMgr;
                
        CompositeDlg(HWND hwMtlEdit, IMtlParams *imp, Composite *m); 
        ~CompositeDlg();
        BOOL PanelProc(HWND hDlg, UINT message, WPARAM wParam, 
            LPARAM lParam );     
        void VScroll(int code, short int cpos );
        void LoadDialog(BOOL draw);  // stuff params into dialog
        void ReloadDialog();
        void UpdateMtlDisplay();        
        void UpdateSubTexNames();
        void ActivateDlg(BOOL onOff);
        void Invalidate();
        void Destroy(HWND hWnd);
        void SetNumMaps();
        void DragAndDrop(int ifrom, int ito);

        // methods inherited from ParamDlg:
        Class_ID ClassID() {return compClassID;  }
        void SetThing(ReferenceTarget *m);
        ReferenceTarget* GetThing() {return (ReferenceTarget *)theTex;}
        void DeleteThis() { delete this;  } 
        void SetTime(TimeValue t);
        int FindSubTexFromHWND(HWND hw);
    };


class Composite: public MultiTex { 
    public:         
        Tab<Texmap*> subTex;
        Tab<BOOL>mapOn;
        Interval ivalid;
        int offset;
        int rollScroll;
        CompositeDlg *paramDlg;

        BOOL Param1;
        IParamBlock2 *pblock;   // ref #0       

    
        Composite();
        ParamDlg* CreateParamDlg(HWND hwMtlEdit, IMtlParams *imp);
        void ClampOffset();
        void Update(TimeValue t, Interval& valid);
        void Init();
        void Reset();
        Interval Validity(TimeValue t) 
        {Interval v; Update(t,v); return ivalid;}
        void NotifyChanged();       
        void SetNumSubTexmaps(int n) { SetNumMaps(n); }
        void SetNumMaps(int n);

        // Evaluate the color of map for the context.
        AColor EvalColor(ShadeContext& sc);
        
        // For Bump mapping, need a perturbation to apply to a normal.
        // Leave it up to the Texmap to determine how to do this.
        Point3 EvalNormalPerturb(ShadeContext& sc);     

        // Methods to access texture maps of material
        int NumSubTexmaps() {return subTex.Count();}
        Texmap* GetSubTexmap(int i) {return subTex[i];}     
        void SetSubTexmap(int i, Texmap *m);
        TSTR GetSubTexmapSlotName(int i);       

        Class_ID ClassID() {return compClassID;}
        SClass_ID SuperClassID() {return TEXMAP_CLASS_ID;}
        void GetClassName(TSTR& s);
        void DeleteThis() {delete this;}

        int NumSubs() {return subTex.Count();}
        Animatable* SubAnim(int i) {return subTex[i];}
        TSTR SubAnimName(int i);
        int SubNumToRefNum(int subNum) {return subNum+1;}

        // From ref
        int NumRefs() {return subTex.Count()+1;}
        RefTargetHandle GetReference(int i) {
                        if (i==0) return pblock;
                        else return subTex[i-1];
                        }
        void SetReference(int i, RefTargetHandle rtarg) {
                        if(i==0) pblock = (IParamBlock2*) rtarg;
                        else subTex[i-1] = (Texmap*)rtarg;
                        }

        RefTargetHandle Clone(RemapDir &remap = NoRemap());
        RefResult NotifyRefChanged( Interval changeInt, 
            RefTargetHandle hTarget, 
           PartID& partID, RefMessage message );

        // IO
        IOResult Save(ISave *isave);
        IOResult Load(ILoad *iload);
        int RemapRefOnLoad(int iref) ;

// JBW: direct ParamBlock access is added
        int NumParamBlocks() { return 1; }                  
        IParamBlock2* GetParamBlock(int i) { return pblock; } 
        IParamBlock2* GetParamBlockByID(BlockID id) 
        { return (pblock->ID() == id) ? pblock : NULL; } 


    };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

static Class_ID rgbmultClassID(RGBMULT_CLASS_ID,0);

#define RGBM_NSUBTEX 2    // number of texture map slots
#define RGBM_NCOLS 2

class RGBMult: public Texmap { 
    public:
    BOOL Param1;
    IParamBlock2 *pblock;   // ref #0
    Texmap* subTex[RGBM_NSUBTEX];  // refs 1,2;
    BOOL mapOn[RGBM_NSUBTEX];
    Color col[RGBM_NCOLS];
    Interval ivalid;
    int alphaFrom;
    BOOL rollScroll;
    BOOL loadingOld;
        RGBMult();
        ParamDlg* CreateParamDlg(HWND hwMtlEdit, IMtlParams *imp);
        void Update(TimeValue t, Interval& valid);
        void Init();
        void Reset();
        Interval Validity(TimeValue t) 
        { Interval v; Update(t,v); return ivalid; }

        void NotifyChanged();

        void SetColor(int i, Color c, TimeValue t);

        // Evaluate the color of map for the context.
        AColor EvalColor(ShadeContext& sc);
        float EvalMono(ShadeContext& sc);
        AColor EvalFunction(ShadeContext& sc, float u, float v, float du, 
            float dv);

        // For Bump mapping, need a perturbation to apply to a normal.
        // Leave it up to the Texmap to determine how to do this.
        Point3 EvalNormalPerturb(ShadeContext& sc);

        // Methods to access texture maps of material
        int NumSubTexmaps() { return RGBM_NSUBTEX; }
        Texmap* GetSubTexmap(int i) { return subTex[i]; }
        void SetSubTexmap(int i, Texmap *m);
        TSTR GetSubTexmapSlotName(int i);

        Class_ID ClassID() {    return rgbmultClassID; }
        SClass_ID SuperClassID() { return TEXMAP_CLASS_ID; }
        void GetClassName(TSTR& s);
        void DeleteThis() { delete this; }  

        int NumSubs() { return RGBM_NSUBTEX+1; }  
        Animatable* SubAnim(int i);
        TSTR SubAnimName(int i);
        int SubNumToRefNum(int subNum) { return subNum; }

        // From ref
        int NumRefs() { return RGBM_NSUBTEX+1; }
        RefTargetHandle GetReference(int i);
        void SetReference(int i, RefTargetHandle rtarg);
        int RemapRefOnLoad(int iref); 

        RefTargetHandle Clone(RemapDir &remap = NoRemap());
        RefResult NotifyRefChanged( Interval changeInt, 
            RefTargetHandle hTarget, 
           PartID& partID, RefMessage message );

        // IO
        IOResult Save(ISave *isave);
        IOResult Load(ILoad *iload);

// JBW: direct ParamBlock access is added
        int NumParamBlocks() { return 1; }                  
        IParamBlock2* GetParamBlock(int i) { return pblock; } 
        IParamBlock2* GetParamBlockByID(BlockID id) 
        { return (pblock->ID() == id) ? pblock : NULL; }


    };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

#define PARTAGE_CLASSID Class_ID(0x8d618ea4,0x49bbe8cf)


#define PA_NSUBTEX  3

class PartAgeTex : public Texmap { 
    public:
        static ParamDlg* texoutDlg;
        IParamBlock2 *pblock;       // ref 0        
        TextureOutput *texout;      // ref 1
        Texmap* subTex[PA_NSUBTEX]; // ref 2-4


        // Caches
        Interval ivalid;
        CRITICAL_SECTION csect;
        Color col1, col2, col3;
        int usemap1, usemap2, usemap3;
        float p1, p2, p3;       

        PartAgeTex();
        ~PartAgeTex() {DeleteCriticalSection(&csect);}

        ParamDlg* CreateParamDlg(HWND hwMtlEdit, IMtlParams *imp);      
        void Update(TimeValue t, Interval& valid);
        void Init();
        void Reset();
        Interval Validity(TimeValue t) {Update(t,FOREVER); return ivalid;}

        // Evaluation
        AColor EvalColor(ShadeContext& sc);
        float EvalMono(ShadeContext& sc);
        AColor EvalFunction(ShadeContext& sc, float u, float v, 
            float du, float dv);        
        Point3 EvalNormalPerturb(ShadeContext& sc);     

        // Methods to access texture maps of material
        int NumSubTexmaps() {return PA_NSUBTEX;}
        Texmap* GetSubTexmap(int i) {return subTex[i];}
        void SetSubTexmap(int i, Texmap *m);
        TSTR GetSubTexmapSlotName(int i);

        Class_ID ClassID() {return PARTAGE_CLASSID;}
        SClass_ID SuperClassID() {return TEXMAP_CLASS_ID;}
        void GetClassName(TSTR& s);
        void DeleteThis() {delete this;}    

        int NumSubs() {return 5;}
        Animatable* SubAnim(int i);
        TSTR SubAnimName(int i);
        int SubNumToRefNum(int subNum) {return subNum;}

        int NumRefs() {return 5;}
        RefTargetHandle GetReference(int i);
        void SetReference(int i, RefTargetHandle rtarg);

        IOResult Load(ILoad *iload);
        IOResult Save(ISave *isave);
        RefTargetHandle Clone(RemapDir &remap = NoRemap());
        RefResult NotifyRefChanged( Interval changeInt, 
            RefTargetHandle hTarget, 
           PartID& partID, RefMessage message);

// JBW: direct ParamBlock access is added
        int NumParamBlocks() { return 1; }
        IParamBlock2* GetParamBlock(int i) { return pblock; } 
        IParamBlock2* GetParamBlockByID(BlockID id) 
        { return (pblock->ID() == id) ? pblock : NULL; } 
        BOOL SetDlgThing(ParamDlg* dlg);

    };


//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

class MorphTarget {
    public:
        Object *obj;
        TSTR *name;
        Matrix3 tm;
        int refCount;
        MorphTarget(Object *o,TSTR &n,Matrix3 &m) 
        {obj=0;name=new TSTR(n);refCount=1;tm = m;}
        MorphTarget() {obj=NULL;refCount=0;name=NULL;tm=Matrix3(1);}
    };

class MorphTargList : public Tab<MorphTarget> {
    public:
        int AddTarg(Object *obj,TSTR &name,Matrix3 &tm,ReferenceMaker *maker,
            int offset);
        BOOL DeleteTarg(int i,ReferenceMaker *maker);
        void ForceDeleteTarg(int i,int offset,ReferenceMaker *maker);
        void SetSize(int size);
        ~MorphTargList();
    };

template <class KT>
class GenMorphCont : public MorphControl {
    public:
        MorphTargList targs;
        KT keys;
        ObjectState ob;
        Interval obValid;
        int version, flaggedTarg;
        BOOL lockCache;

        GenMorphCont();
        ~GenMorphCont();
        virtual void Update(TimeValue t,TimeValue realT)=0;
        virtual void HoldTrack()=0;
        void FreeCache();
        int FindKey(TimeValue t);
        void GetInterpVal(TimeValue t,int &n0, int &n1, float &u);
        void Invalidate();
        TimeValue ProcessORT(TimeValue t);
        
        // Animatable methods
        SClass_ID SuperClassID() {return CTRL_MORPH_CLASS_ID;}
        int NumKeys() {return keys.Count();}
        TimeValue GetKeyTime(int index) {return keys[index].time;}
        int GetTrackVSpace( int lineHeight ) {return 1;}
        BOOL IsAnimated() {return keys.Count()>=1;}

        void MapKeys(TimeMap *map,DWORD flags );
        void DeleteKeys( DWORD flags );
        void CloneSelectedKeys(BOOL offset);
        void DeleteTime( Interval iv, DWORD flags );
        void ReverseTime( Interval iv, DWORD flags );
        void ScaleTime( Interval iv, float s);
        void InsertTime( TimeValue ins, TimeValue amount );
        void AddNewKey(TimeValue t,DWORD flags);
        int GetSelKeyCoords(TimeValue &t, float &val,DWORD flags);
        void SetSelKeyCoords(TimeValue t, float val,DWORD flags);
        BOOL CanCopyTrack(Interval iv,DWORD flags) {return 0;}
        BOOL CanPasteTrack(TrackClipObject *cobj,Interval iv,DWORD flags) 
        {return FALSE;} //{return (cobj && (cobj->ClassID()==ClassID()));}
        TrackClipObject *CopyTrack(Interval iv,DWORD flags);
        void PasteTrack(TrackClipObject *cobj,Interval iv,DWORD flags);
        Interval GetTimeRange(DWORD flags);
        void EditTimeRange(Interval range,DWORD flags);
        int HitTestTrack(TrackHitTab& hits,Rect& rcHit,Rect& rcTrack,
            float zoom,int scroll,DWORD flags );
        int PaintTrack(ParamDimensionBase *dim,HDC hdc,Rect& rcTrack,
            Rect& rcPaint,float zoom,int scroll,DWORD flags );
        BOOL GetNextKeyTime(TimeValue t,DWORD flags,TimeValue &nt);
        void SelectKeys(TrackHitTab& sel, DWORD flags);
        void SelectKeyByIndex(int i,BOOL sel);
        BOOL IsKeySelected(int i);
        int NumSelKeys();
        void FlagKey(TrackHitRecord hit);
        int GetFlagKeyIndex();          
        int TrackParamsType() {return TRACKPARAMS_KEY;}
        BOOL SupportTimeOperations() {return TRUE;} 

        // Control methods
        void Copy(Control *from) {}
        void CommitValue(TimeValue t) {}
        void RestoreValue(TimeValue t) {}
        BOOL IsLeaf() {return TRUE;}            
        void SetValue(TimeValue t, void *val, int commit=1, 
            GetSetMethod method=CTRL_ABSOLUTE);
        void MouseCycleCompleted(TimeValue t);
        int GetFlaggedTarget() {return flaggedTarg;}

        // Morph control methods
        int NumMorphTargs() {return targs.Count();}
        Object *GetMorphTarg(int i) {return targs[i].obj;}
        void GetMorphTargName(int i,TSTR &name) {name = *targs[i].name;}
        void SetMorphTargName(int i,TSTR name) {*targs[i].name = name;
        NotifyDependents(FOREVER,0,REFMSG_NODE_NAMECHANGE);}
        Matrix3 GetMorphTargTM(int i) {return targs[i].tm;}
        BOOL ValidTarget(TimeValue t,Object *obj);
        void DeleteMorphTarg(int i);
        BOOL HasUVW();
        void SetGenUVW(BOOL sw);

        void DeleteThis() {delete this;}

        int NumSubs();
        Animatable* SubAnim(int i);
        TSTR SubAnimName(int i);
        
        // Ref methods
        int NumRefs();
        RefTargetHandle GetReference(int i);
        void SetReference(int i, RefTargetHandle rtarg);
        
        IOResult Save(ISave *isave);
        IOResult Load(ILoad *iload);

        RefResult NotifyRefChanged(Interval changeInt, 
            RefTargetHandle hTarget, 
           PartID& partID, RefMessage message);
    };

// Key flags
#define MK_KEY_SELECTED    (1<<0) 
#define MK_KEY_FLAGGED     (1<<1)
#define MK_MULTS_VALID     (1<<2)

// Track flags
#define MK_TRACK_INVALID   (1<<0)
#define MK_RANGE_UNLOCKED  (1<<1)

class MorphKey {
    public:         
        DWORD flags;
        TimeValue time; 

        void SetFlag(DWORD mask) {flags|=(mask);}
        void ClearFlag(DWORD mask) {flags &= ~(mask);}
        BOOL TestFlag(DWORD mask) {return(flags&(mask)?1:0);}
    };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#define CUBICMORPHCONT_CLASS_ID 0x09923023

class CubicMorphKey : public MorphKey {
    public:         
        int targ;
        float tens, cont, bias;
        float k, l, m, n;
        CubicMorphKey(TimeValue t,int targ) {
            time  = t;
            flags = 0;
            this->targ = targ;
            tens = cont = 0.0f;
            bias = k = l = m = n = 0.0f;
            }
        CubicMorphKey() {
            flags = 0;
            time  = 0;
            targ  = 0;
            tens = cont = 0.0f;
            bias = k = l = m = n = 0.0f;
            }
        
        void Invalidate();
        void ComputeMults();
    };

class CubicMorphKeyTab : public Tab<CubicMorphKey> {
    public:
        DWORD flags;
        Interval range;

        CubicMorphKeyTab() {
            flags = 0;
            }

        void SetFlag(DWORD mask) {flags|=(mask);}
        void ClearFlag(DWORD mask) {flags &= ~(mask);}
        BOOL TestFlag(DWORD mask) {return(flags&(mask)?1:0);}

        void AddNewKey(TimeValue t,int targ,BOOL sel=FALSE) {
            CubicMorphKey key(t,targ);
            if (sel) key.SetFlag(MK_KEY_SELECTED);
            Append(1,&key,5);
            Invalidate();
            }
        
        void Clone(int i) {
            CubicMorphKey key = (*this)[i];
            Append(1,&key,5);
            }
        
        void Invalidate() {
            SetFlag(MK_TRACK_INVALID);
            }

        void CheckForDups() {
            // Check for keys that landed on top of each other
            for (int i=0; i<Count()-1; i++) {
                if ((*this)[i].time==(*this)[i+1].time) {
                    if ((*this)[i].TestFlag(MK_KEY_SELECTED)) {
                        Delete(i+1,1);
                    } else {
                        Delete(i,1);                        
                        }
                    i--;
                    }
                }                       
            }

        void Update();
        IOResult Save(ISave *isave);
        IOResult Load(ILoad *iload);
    };

class CubicMorphCont : public GenMorphCont<CubicMorphKeyTab> {
    public:                         
        void Update(TimeValue t,TimeValue realT);
        void HoldTrack();
        void CalcFirstCoef(float *v,float *c);
        void CalcLastCoef(float *v,float *c);
        void CalcMiddleCoef(float *v,int *knum,float *c);

        // Animatable methods
        Class_ID ClassID() {return Class_ID(CUBICMORPHCONT_CLASS_ID,0);}  
        void GetClassName(TSTR& s);
        void EditTrackParams(TimeValue t,ParamDimensionBase *dim,
            TCHAR *pname,HWND hParent,IObjParam *ip,DWORD flags);

        // Control methods
        void GetValue(TimeValue t, void *val, Interval &valid, 
            GetSetMethod method);
        void DeleteMorphTarg(int i);

        RefTargetHandle Clone(RemapDir& remap);
        void Copy(Control *from);
    };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

#define BARYMORPHCONT_CLASS_ID 0x09923022

class TargetWeight {
    public:
        int targ;
        float percent;
        TargetWeight() {targ=0;percent=0.0f;}
        TargetWeight(int t,float p) {targ=t;percent=p;}
    };

class BaryMorphKey : public MorphKey {
    public:                 
        float tens, cont, bias;
        float k, l, m, n;
        Tab<TargetWeight> *wts;

        BaryMorphKey(TimeValue t,int targ) {
            time  = t;
            flags = 0;          
            tens = cont = 0.0f;         
            bias = k = l = m = n = 0.0f;
            wts = new Tab<TargetWeight>;
            TargetWeight wt(targ,1.0f);
            WTS().Append(1,&wt);
            }
        BaryMorphKey() {
            flags = 0;
            time  = 0;          
            tens = cont = 0.0f;
            bias = k = l = m = n = 0.0f;
            wts = new Tab<TargetWeight>;
            }
        
        BaryMorphKey& operator=(BaryMorphKey &src) {
            MorphKey::operator=(src);
            tens = src.tens; cont = src.cont; bias = src.bias;
            k = src.k; l = src.l; m = src.m; n = src.n;
            wts = new Tab<TargetWeight>;
            *wts = *src.wts;
            return *this;
            }
            
        Tab<TargetWeight> &WTS() {return *wts;}
        void Invalidate();
        void ComputeMults();
        void TargetDeleted(int t);
        float GetWeight(int t);
        void SetWeight(int t,float w);
    };

class BaryMorphKeyTab : public Tab<BaryMorphKey> {
    public:
        DWORD flags;
        Interval range;

        BaryMorphKeyTab() {
            flags = 0;
            }

        void SetFlag(DWORD mask) {flags|=(mask);}
        void ClearFlag(DWORD mask) {flags &= ~(mask);}
        BOOL TestFlag(DWORD mask) {return(flags&(mask)?1:0);}

        void AddNewKey(TimeValue t,int targ,BOOL sel=FALSE) {
            BaryMorphKey key(t,targ);
            if (sel) key.SetFlag(MK_KEY_SELECTED);
            Append(1,&key,5);
            Invalidate();
            }
        
        void Clone(int i) {
            BaryMorphKey key;
            key = (*this)[i];
            Append(1,&key,5);
            }
        
        void Invalidate() {
            SetFlag(MK_TRACK_INVALID);
            }

        void CheckForDups() {
            // Check for keys that landed on top of each other
            for (int i=0; i<Count()-1; i++) {
                if ((*this)[i].time==(*this)[i+1].time) {
                    if ((*this)[i].TestFlag(MK_KEY_SELECTED)) {
                        delete (*this)[i+1].wts;
                        Delete(i+1,1);
                    } else {
                        delete (*this)[i].wts;
                        Delete(i,1);                        
                        }
                    i--;
                    }
                }                       
            }

        void Update();
        IOResult Save(ISave *isave);
        IOResult Load(ILoad *iload);

        BaryMorphKeyTab& operator=(BaryMorphKeyTab &src) {
            Tab<BaryMorphKey>::operator=(src);
            for (int i=0; i<Count(); i++) {
                (*this)[i].wts = new Tab<TargetWeight>(*(*this)[i].wts);
                }
            range = src.range;
            flags = src.flags;
            return *this;
            }
    };


class BaryMorphCont : public GenMorphCont<BaryMorphKeyTab> {
    public:                         
        void Update(TimeValue t,TimeValue realT);
        void HoldTrack();
        void CalcFirstCoef(float *v,float *c);
        void CalcLastCoef(float *v,float *c);
        void CalcMiddleCoef(float *v,int *knum,float *c);

        // Animatable methods
        Class_ID ClassID() {return Class_ID(BARYMORPHCONT_CLASS_ID,0);}  
        void GetClassName(TSTR& s);
        void EditTrackParams(TimeValue t,ParamDimensionBase *dim,
            TCHAR *pname,HWND hParent,IObjParam *ip,DWORD flags);
        void AddNewKey(TimeValue t,DWORD flags);

        // Control methods
        void GetValue(TimeValue t, void *val, Interval &valid, 
            GetSetMethod method);
        void DeleteMorphTarg(int i);

        RefTargetHandle Clone(RemapDir& remap);
        void Copy(Control *from);
        
    };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

typedef struct
{ Point3 pts[8];
  Point3 Suboffset;}
ptlst;

typedef struct
{  Tab<ptlst> bpts;
   int numboxes;
} boxlst;

typedef struct
{ Point3 vel;
  int K;
  TimeValue oneframe;
  BOOL inaxis;
}InDirInfo;

typedef struct{
 TimeValue tl;
 int gennum;
} TimeAndGen;

typedef struct{
  Tab<TimeAndGen> tl;
} TimeLst;

const int BASE_NLEN=16;
typedef TCHAR AName[BASE_NLEN];

typedef struct{
  int lastmin,lastcollide;
}oldipc;

typedef Tab<Mtl *>Mtllst;

typedef struct
{ float dirchaos,spchaos,scchaos;
  int spsign,scsign,invel,spconst,scconst,axisentered;
  Point3 Axis;
  float axisvar;
} SpawnVars;

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------


#define PB_VPTPARTICLES     0
#define PB_RNDPARTICLES     1
#define PB_DROPSIZE         2
#define PB_SPEED            3
#define PB_VARIATION        4
#define PB_DISPTYPE         5
#define PB_STARTTIME        6
#define PB_LIFETIME         7
#define PB_EMITTERWIDTH     8
#define PB_EMITTERHEIGHT    9
#define PB_HIDEEMITTER      10
#define PB_BIRTHRATE        11
#define PB_CONSTANT         12
#define PB_RENDER           13
#define PB_TUMBLE           14
#define PB_SCALE            15


//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

#define PB_VPTPARTICLES     0
#define PB_RNDPARTICLES     1
#define PB_DROPSIZE         2
#define PB_SPEED            3
#define PB_VARIATION        4
#define PB_DISPTYPE         5
#define PB_STARTTIME        6
#define PB_LIFETIME         7
#define PB_EMITTERWIDTH     8
#define PB_EMITTERHEIGHT    9
#define PB_HIDEEMITTER      10
#define PB_BIRTHRATE        11
#define PB_CONSTANT         12
#define PB_RENDER           13
#define PB_TUMBLE           14
#define PB_SCALE            15

#define PB_VPTPARTICLES     0
#define PB_RNDPARTICLES     1
#define PB_DROPSIZE         2
#define PB_SPEED            3
#define PB_VARIATION        4
#define PB_DISPTYPE         5
#define PB_STARTTIME        6
#define PB_LIFETIME         7
#define PB_EMITTERWIDTH     8
#define PB_EMITTERHEIGHT    9
#define PB_HIDEEMITTER      10
#define PB_BIRTHRATE        11
#define PB_CONSTANT         12
#define PB_RENDER           13
#define PB_TUMBLE           14
#define PB_SCALE            15

#define PB_VPTPARTICLES     0
#define PB_RNDPARTICLES     1
#define PB_DROPSIZE         2
#define PB_SPEED            3
#define PB_VARIATION        4
#define PB_DISPTYPE         5
#define PB_STARTTIME        6
#define PB_LIFETIME         7
#define PB_EMITTERWIDTH     8
#define PB_EMITTERHEIGHT    9
#define PB_HIDEEMITTER      10
#define PB_BIRTHRATE        11
#define PB_CONSTANT         12
#define PB_RENDER           13
#define PB_TUMBLE           14
#define PB_SCALE            15

static Class_ID PCLOUD_CLASS_ID(0x1c0f3d2f, 0x30310af9);

#define PB_PCLD_CREATEIN         0
#define PB_PCLD_SPEED         1
#define PB_PCLD_SPEEDVAR         2
#define PB_PCLD_SPEEDDIR         3
#define PB_PCLD_DIRX             4
#define PB_PCLD_DIRY             5
#define PB_PCLD_DIRZ             6
#define PB_PCLD_DIRVAR           7

#define PB_PCLD_BIRTHMETHOD      8
#define PB_PCLD_PBIRTHRATE       9
#define PB_PCLD_PTOTALNUMBER     10
#define PB_PCLD_EMITSTART        11
#define PB_PCLD_EMITSTOP         12
#define PB_PCLD_DISPUNTIL        13
#define PB_PCLD_LIFE             14
#define PB_PCLD_LIFEVAR          15
#define PB_PCLD_CUSTOMMTL        16
#define PB_PCLD_SIZE             17
#define PB_PCLD_SIZEVAR          18
#define PB_PCLD_GROWTIME         19
#define PB_PCLD_FADETIME         20
#define PB_PCLD_RNDSEED          21
#define PB_PCLD_EMITRWID         22
#define PB_PCLD_EMITRHEIGHT      23
#define PB_PCLD_EMITRDEPTH       24

#define PB_PCLD_EMITRHID         25

#define PB_PCLD_PARTICLECLASS    26
#define PB_PCLD_PARTICLETYPE     27
#define PB_PCLD_METATENSION      28
#define PB_PCLD_METATENSIONVAR   29
#define PB_PCLD_METACOURSE       30
#define PB_PCLD_METAAUTOCOARSE   31
#define PB_PCLD_USESUBTREE       32
#define PB_PCLD_ANIMATIONOFFSET  33
#define PB_PCLD_OFFSETAMOUNT     34
#define PB_PCLD_VIEWPORTSHOWS    35
#define PB_PCLD_DISPLAYPORTION   36
#define PB_PCLD_MAPPINGTYPE      37
#define PB_PCLD_MAPPINGTIME      38
#define PB_PCLD_MAPPINGDIST      39
                        
#define PB_PCLD_SPINTIME         40
#define PB_PCLD_SPINTIMEVAR      41
#define PB_PCLD_SPINPHASE        42
#define PB_PCLD_SPINPHASEVAR     43
#define PB_PCLD_SPINAXISTYPE     44
#define PB_PCLD_SPINAXISX        45
#define PB_PCLD_SPINAXISY        46
#define PB_PCLD_SPINAXISZ        47
#define PB_PCLD_SPINAXISVAR      48

#define PB_PCLD_EMITVINFL        49
#define PB_PCLD_EMITVMULT        50
#define PB_PCLD_EMITVMULTVAR     51

#define PB_PCLD_BUBLAMP          52
#define PB_PCLD_BUBLAMPVAR       53
#define PB_PCLD_BUBLPER          54
#define PB_PCLD_BUBLPERVAR       55
#define PB_PCLD_BUBLPHAS         56
#define PB_PCLD_BUBLPHASVAR      57

#define PB_PCLD_STRETCH          58

#define PB_PCLD_SPAWNTYPE        59
#define PB_PCLD_SPAWNGENS        60
#define PB_PCLD_SPAWNCOUNT       61
#define PB_PCLD_SPAWNDIRCHAOS    62
#define PB_PCLD_SPAWNSPEEDCHAOS  63
#define PB_PCLD_SPAWNSPEEDSIGN   64
#define PB_PCLD_SPAWNINHERITV    65
#define PB_PCLD_SPAWNSCALECHAOS  66
#define PB_PCLD_SPAWNSCALESIGN   67
#define PB_PCLD_SPAWNLIFEVLUE    68
#define PB_PCLD_SPAWNSPEEDFIXED  69
#define PB_PCLD_SPAWNSCALEFIXED  70
#define PB_PCLD_METACOURSEV      71
#define PB_PCLD_SPAWNPERCENT     72
#define PB_PCLD_SPAWNMULTVAR     73
#define PB_PCLD_PCNOTDRAFT       74
#define PB_PCLD_SPAWNDIEAFTER    75
#define PB_PCLD_SPAWNDIEAFTERVAR 76

#define PB_PCLD_PCIPCOLLIDE_ON       77
#define PB_PCLD_PCIPCOLLIDE_STEPS    78
#define PB_PCLD_PCIPCOLLIDE_BOUNCE   79
#define PB_PCLD_PCIPCOLLIDE_BOUNCEVAR 80


#define BASER           4

typedef struct {
 float Ts,Ts0,LamTs,Mltvar;
 TimeValue L,showframe,DL,persist;
 Point3 V,W,RV;
 int themtl,gennum,SpVar;
 float Vsz,A,LamA,To,pvar;
} PCSavePt;

typedef struct {
 float Size,VSz,VSpin,Phase,VPhase,Speed,VSpeed;
 float bstr,bstrvar,ToAmp,VToAmp;
 float ToPhase,VToPhase,VToPeriod,DirVar;
 int axisentered,direntered,sym;
 TimeValue Spin,ToPeriod,Life,Vl,persist;
float len,width,depth,axisvar,pvar;
 Point3 Ve,Dir,Axis;
} PCVelDir;

class PCPickOperand;
class PCPickNorm;
class PCloudParticle;
class PCloudParticleDraw : public CustomParticleDisplay {
    public:
        BOOL firstpart;
        PCloudParticle *obj;
        int disptype,ptype,bb,anifr,anioff;
        boxlst *bboxpt;
        TimeValue t;
        InDirInfo indir;

        PCloudParticleDraw() {obj=NULL;}
        BOOL DrawParticle(GraphicsWindow *gw,ParticleSys &parts,int i);
    };

class PCloudParticle : public SimpleParticle, IParamArray {
    public:
        PCloudParticleDraw thePCloudDraw;
        PCloudParticle();
        ~PCloudParticle();
        static IParamMap *pmapParam;
        static IParamMap *pmapPGen;
        static IParamMap *pmapPType;
        static IParamMap *pmapPSpin;
        static IParamMap *pmapEmitV;
        static IParamMap *pmapBubl;
        static IParamMap *pmapSpawn;
        static int createmeth;
        static HWND hbubl;
        int stepSize,size,maincount,fragflags;
        static custsettings;
        Mesh *cmesh,*dispmesh;
        Box3 *cmbb;
        TimeValue dispt;
        INode *custnode,*distnode,*cnode,*mbase;
        TSTR custname,distname,normname;
        DWORD flags;
        ULONG dflags;
        BOOL cancelled,wasmulti;
        static BOOL creating;
        static PCPickOperand pickCB;
        static PCPickNorm pickNorm;
        Mtl *origmtl;

        Point3 boxcenter;
        int CustMtls;
        Tab<int> nmtls;
        TimeLst times;
        void GetTimes(TimeLst &times,TimeValue t,int anifr,int ltype);
        void TreeDoGroup(INode *node,Matrix3 tspace,Mesh *cmesh,
            Box3 *cmbb,int *numV,int *numF,int *tvnum,int *ismapped,
            TimeValue t,int subtree,int custmtl);
        void CheckTree(INode *node,Matrix3 tspace,Mesh *cmesh,
            Box3 *cmbb,int *numV,int *numF,int *tvnum,int *ismapped,
            TimeValue t,int subtree,int custmtl);
        void GetMesh(TimeValue t,int subtree,int custmtl);
        void GetNextBB(INode *node,int subtree,int *count,int *tabmax,
            Point3 boxcenter,TimeValue t,int tcount,INode *onode);
        void DoGroupBB(INode *node,int subtree,int *count,int *tabmax,
            Point3 boxcenter,TimeValue t,int tcount,INode *onode);
        void GetallBB(INode *custnode,int subtree,TimeValue t);

        void SetUpList();
        void AddToList(INode *newnode,int i,BOOL add);
        void DeleteFromList(int nnum,BOOL all);
        Tab<INode*> nlist;
        Tab<int> llist;
        int deftime;
        int NumRefs() {return BASER+nlist.Count();}
        RefTargetHandle GetReference(int i);
        void SetReference(int i, RefTargetHandle rtarg);        
        RefResult NotifyRefChanged( Interval changeInt,
            RefTargetHandle hTarget, 
           PartID& partID, RefMessage message);
        void SetUpLifeList();
        void AddToLifeList(int newlife);
        void DeleteFromLifeList(int nnum);
        void ShowName(int dist);
        static AName *NameLst;
        static HWND hexts,hParams2,hptype,hgen,hparam,hrot,spawn;
        static ICustEdit *custCtrlEdit;

        void GetWorldBoundBox(TimeValue t, INode *inode, ViewExp* vpt, 
            Box3& box);
        int CountLive();
        int rcounter,vcounter;
        oldipc lc;
        static IObjParam *ip;
        // Animatable methods       
        void DeleteThis() {delete this;}
        void MapKeys(TimeMap *map,DWORD flags);
        int RenderBegin(TimeValue t, ULONG flags);      
        int RenderEnd(TimeValue t);

        // From SimpleParticle
        Interval GetValidity(TimeValue t);      
        BOOL EmitterVisible();      
        MarkerType GetMarkerType(); 
        PCSavePt *sdata;
        unsigned int rseed;

        // From BaseObject
        int IsInstanceDependent() {return 1;}
        void GetFilename(TCHAR *filename);
        void SetupTargetList();
        int SaveSettings(int overwrite,TCHAR *newname);
        int GetSettings(int setnum,TCHAR *newname);
        int RemSettings(int setnum,TCHAR *newname);
        IOResult Load(ILoad *iload);
        IOResult Save(ISave *isave);
        void AssignMtl(INode *node,INode *topnode,int subtree,
            TimeValue t);
        void DoGroupMtls(INode *node,int subtree,int *numsubs,
            int *numtabs,int *tabmax,TimeValue t);
        void RetrieveMtls(INode *node,int subtree,int *numsubs,
            int *numtabs,int *tabmax,TimeValue t);
        void GetSubs(INode *node,INode *topnode,int subtree,TimeValue t);
        void CntDoGroupMtls(INode *node,int subtree,int *numsubs,
            int *numtabs,int *tabmax,TimeValue t);
        void CntRetrieveMtls(INode *node,int subtree,int *numsubs,
            int *numtabs,int *tabmax,TimeValue t);
        BOOL backpatch;
        Mtllst mttab;
        TimeValue ParticleLife(TimeValue t, int i);
        Point3 ParticlePosition(TimeValue t,int i);
        Point3 ParticleVelocity(TimeValue t,int i);     
        float ParticleSize(TimeValue t,int i);
        int ParticleCenter(TimeValue t,int i);
        void DoSpawn(int j,int spmult,SpawnVars spvars,
            TimeValue lvar,BOOL emits);

        CreateMouseCallBack* GetCreateMouseCallBack();

        TCHAR *GetObjectName();
        void BeginEditParams( IObjParam *ip, ULONG flags,Animatable *prev);
        void EndEditParams( IObjParam *ip, ULONG flags,Animatable *next);
        void BuildEmitter(TimeValue t, Mesh& amesh);
        void BirthParticle(INode *node,TimeValue bt,int num,
            PCVelDir *ptvel,Mesh* amesh,Point3* fnorms,Matrix3 disttm);
        BOOL ComputeParticleStart(TimeValue t0,int c);
        // From GeomObject
        Mesh* GetRenderMesh(TimeValue t, INode *inode, View& view, 
            BOOL& needDelete);
        // Animatable methods       
        Class_ID ClassID() {return PCLOUD_CLASS_ID;} 
        // From ref
        RefTargetHandle Clone(RemapDir& remap = NoRemap());     

        // From Simple Particle
        void UpdateParticles(TimeValue t,INode *node);
        ParamDimension *GetParameterDim(int pbIndex);
        TSTR GetParameterName(int pbIndex);
        void InvalidateUI();
        int Display(TimeValue t, INode* inode, ViewExp *vpt, int flags);
        int HitTest(TimeValue t, INode *inode, int type, int crossing, 
            int flags, 
        IPoint2 *p, ViewExp *vpt);
        void MovePart(int j,TimeValue dt,BOOL fullframe,int tpf);
        void ResetSystem(TimeValue t,BOOL full=TRUE);
    };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

static Class_ID SUPRSPRAY_CLASS_ID(0x74f811e3, 0x21fb7b57);
static Class_ID BLIZZARD_CLASS_ID(0x5835054d, 0x564b40ed);

#define PBBLIZ_OFFAXIS              0
#define PBBLIZ_AXISSPREAD           1
#define PBBLIZ_OFFPLANE             2
#define PBBLIZ_PLANESPREAD          3
#define PBBLIZ_SPEED                4
#define PBBLIZ_SPEEDVAR             5

#define PBBLIZ_BIRTHMETHOD          6
#define PBBLIZ_PBIRTHRATE           7
#define PBBLIZ_PTOTALNUMBER         8
#define PBBLIZ_EMITSTART            9
#define PBBLIZ_EMITSTOP             10
#define PBBLIZ_DISPUNTIL            11
#define PBBLIZ_LIFE                 12
#define PBBLIZ_LIFEVAR              13
#define PBBLIZ_SUBFRAMEMOVE         14
#define PBBLIZ_SUBFRAMETIME         15
#define PBBLIZ_SIZE                 16
#define PBBLIZ_SIZEVAR              17
#define PBBLIZ_GROWTIME             18
#define PBBLIZ_FADETIME             19
#define PBBLIZ_RNDSEED              20
#define PBBLIZ_EMITRWID             21
#define PBBLIZ_EMITRHID             22

#define PBBLIZ_PARTICLECLASS        23
#define PBBLIZ_PARTICLETYPE         24
#define PBBLIZ_METATENSION          25
#define PBBLIZ_METATENSIONVAR       26
#define PBBLIZ_METACOURSE           27
#define PBBLIZ_METAAUTOCOARSE       28
#define PBBLIZ_USESUBTREE           29
#define PBBLIZ_ANIMATIONOFFSET      30
#define PBBLIZ_OFFSETAMOUNT         31
#define PBBLIZ_VIEWPORTSHOWS        32
#define PBBLIZ_DISPLAYPORTION       33
#define PBBLIZ_MAPPINGTYPE          34
#define PBBLIZ_MAPPINGTIME          35
#define PBBLIZ_MAPPINGDIST          36
                        
#define PBBLIZ_SPINTIME             37
#define PBBLIZ_SPINTIMEVAR          38
#define PBBLIZ_SPINPHASE            39
#define PBBLIZ_SPINPHASEVAR         40
#define PBBLIZ_SPINAXISTYPE         41
#define PBBLIZ_SPINAXISX            42
#define PBBLIZ_SPINAXISY            43
#define PBBLIZ_SPINAXISZ            44
#define PBBLIZ_SPINAXISVAR          45

#define PBBLIZ_EMITVINFL            46
#define PBBLIZ_EMITVMULT            47
#define PBBLIZ_EMITVMULTVAR         48

#define PBBLIZ_SPAWNTYPE            49
#define PBBLIZ_SPAWNGENS            50
#define PBBLIZ_SPAWNCOUNT           51
#define PBBLIZ_SPAWNDIRCHAOS        52
#define PBBLIZ_SPAWNSPEEDCHAOS      53
#define PBBLIZ_SPAWNSPEEDSIGN       54
#define PBBLIZ_SPAWNINHERITV        55
#define PBBLIZ_SPAWNSCALECHAOS      56
#define PBBLIZ_SPAWNSCALESIGN       57
#define PBBLIZ_SPAWNLIFEVLUE        58
#define PBBLIZ_SPAWNSPEEDFIXED      59
#define PBBLIZ_SPAWNSCALEFIXED      60  

#define PBBLIZ_BUBLAMP              61
#define PBBLIZ_BUBLAMPVAR           62
#define PBBLIZ_BUBLPER              63
#define PBBLIZ_BUBLPERVAR           64
#define PBBLIZ_BUBLPHAS             65
#define PBBLIZ_BUBLPHASVAR          66

#define PBBLIZ_STRETCH              67
#define PBBLIZ_CUSTOMMTL            68
#define PBBLIZ_METACOURSEV          69
#define PBBLIZ_SUBFRAMEROT          70
#define PBBLIZ_SPAWNPERCENT         71
#define PBBLIZ_SPAWNMULTVAR         72
#define PBBLIZ_SSNOTDRAFT           73
#define PBBLIZ_SSSPAWNDIEAFTER      74
#define PBBLIZ_SSSPAWNDIEAFTERVAR   75

#define PBBLIZ_IPCOLLIDE_ON         76
#define PBBLIZ_IPCOLLIDE_STEPS      77
#define PBBLIZ_IPCOLLIDE_BOUNCE     78
#define PBBLIZ_IPCOLLIDE_BOUNCEVAR  79

// Blizzard-specific overrides
#define PBBLIZ_TUMBLE                   0
#define PBBLIZ_TUMBLERATE               1
#define PBBLIZ_EMITMAP                  2
#define PBBLIZ_EMITRLENGTH              3
#define PBBLIZ_CUSTOMMTL2               61
#define PBBLIZ_METACOURSEVB             62
#define PBBLIZ_SUBFRAMEROT2             63
#define PBBLIZ_SPAWNPERCENT2            64
#define PBBLIZ_SPAWNMULTVAR2            65
#define PBBLIZ_BLNOTDRAFT               66
#define PBBLIZ_BLSPAWNDIEAFTER          67
#define PBBLIZ_BLSPAWNDIEAFTERVAR       68
#define PBBLIZ_BLIPCOLLIDE_ON           69
#define PBBLIZ_BLIPCOLLIDE_STEPS        70
#define PBBLIZ_BLIPCOLLIDE_BOUNCE       71
#define PBBLIZ_BLIPCOLLIDE_BOUNCEVAR    72

typedef struct {
 float Vsz,Ts,Ts0,LamTs,A,LamA,To;
 float M,Dis,Fo,Mltvar,pvar;
 int themtl,gennum,SpVar;
 TimeValue L,showframe,DL,persist;
 Point3 V,W,RV;
} CSavePt;

class CPickOperand;
class CommonParticle;
class CommonParticleDraw : public CustomParticleDisplay {
    public:
        float tumble,scale;
        BOOL firstpart;
        CommonParticle *obj;
        int disptype,ptype,bb,anifr,anioff;
        boxlst *bboxpt;
        TimeValue t;
        InDirInfo indir;

        CommonParticleDraw() {obj=NULL;}
        BOOL DrawParticle(GraphicsWindow *gw,ParticleSys &parts,int i);
    };

class CommonParticle : public SimpleParticle, IParamArray {
    public:
        CommonParticleDraw theSuprSprayDraw;
        static IParamMap *pmapParam;
        static IParamMap *pmapPGen;
        static IParamMap *pmapPType;
        static IParamMap *pmapPSpin;
        static IParamMap *pmapEmitV;
        static IParamMap *pmapSpawn;
        int stepSize,size;
        static custsettings;
        ULONG dflags;
        Mesh *cmesh,*dispmesh;
        INode *custnode,*cnode;
        TSTR custname;
        DWORD flags;
        BOOL cancelled,wasmulti;
        static BOOL creating;
        static CPickOperand pickCB;
        Mtl *origmtl;

        Point3 boxcenter;
        int CustMtls;
        TimeLst times;
        void GetTimes(TimeLst &times,TimeValue t,int anifr,int ltype);
        void TreeDoGroup(INode *node,Matrix3 tspace,Mesh *cmesh,
            int *numV,int *numF,int *tvnum,int *ismapped,
            TimeValue t,int subtree,int custmtl);
        void CheckTree(INode *node,Matrix3 tspace,Mesh *cmesh,
            int *numV,int *numF,int *tvnum,int *ismapped,TimeValue t,
            int subtree,int custmtl);
        void GetMesh(TimeValue t,int subtree,int custmtl);
        void GetNextBB(INode *node,int subtree,int *count,
            int *tabmax,Point3 boxcenter,TimeValue t,
            int tcount,INode *onode);
        void DoGroupBB(INode *node,int subtree,int *count,
            int *tabmax,Point3 boxcenter,TimeValue t,int tcount,
            INode *onode);
        void GetallBB(INode *custnode,int subtree,TimeValue t);

        Tab<int> nmtls;
        void DoSpawn(int j,int spmult,SpawnVars spvars,TimeValue lvar,
            BOOL emit);
        void SetUpList();
        void AddToList(INode *newnode,int i,BOOL add);
        void DeleteFromList(int nnum,BOOL all);
        Tab<INode*> nlist;
        Tab<int> llist;
        int deftime;
        int maincount,rseed;
        int NumRefs() {return BASER+nlist.Count();}
        RefTargetHandle GetReference(int i);
        void SetReference(int i, RefTargetHandle rtarg);        
        RefResult NotifyRefChanged( Interval changeInt,
            RefTargetHandle hTarget, 
           PartID& partID, RefMessage message);
        void SetUpLifeList();
        void AddToLifeList(int newlife);
        void DeleteFromLifeList(int nnum);
        void ShowName();
        static AName *NameLst;
        static HWND hParams2,hptype,hgen,hparam,hrot,spawn;
        static ICustEdit *custCtrlEdit;
        void ResetSystem(TimeValue t,BOOL full=TRUE);

        void GetWorldBoundBox(TimeValue t, INode *inode, 
            ViewExp* vpt, Box3& box);
        int CountLive();
        int rcounter,vcounter;
        oldipc lc;
        static IObjParam *ip;
        // Animatable methods       
        void DeleteThis() {delete this;}
        void MapKeys(TimeMap *map,DWORD flags);
        int RenderBegin(TimeValue t, ULONG flags);      
        int RenderEnd(TimeValue t);

        // From SimpleParticle
        Interval GetValidity(TimeValue t);      
        BOOL EmitterVisible();      
        MarkerType GetMarkerType(); 
        CSavePt *sdata;

        // From BaseObject
        int IsInstanceDependent() {return 1;}
        Matrix3 TumbleMat(int index,float amount, float scale);
        void GetFilename(TCHAR *filename);
        void SetupTargetList();
        int SaveSettings(int overwrite,TCHAR *newname);
        int GetSettings(int setnum,TCHAR *newname);
        int RemSettings(int setnum,TCHAR *newname);
        IOResult Load(ILoad *iload);
        IOResult Save(ISave *isave);
        void AssignMtl(INode *node,INode *topnode,int subtree,
            TimeValue t);
        void DoGroupMtls(INode *node,int subtree,int *numsubs,
            int *numtabs,int *tabmax,TimeValue t);
        void RetrieveMtls(INode *node,int subtree,int *numsubs,
            int *numtabs,int *tabmax,TimeValue t);
        void GetSubs(INode *node,INode *topnode,int subtree,TimeValue t);
        void CntDoGroupMtls(INode *node,int subtree,int *numsubs,
            int *numtabs,int *tabmax,TimeValue t);
        void CntRetrieveMtls(INode *node,int subtree,int *numsubs,
            int *numtabs,int *tabmax,TimeValue t);
        BOOL backpatch;
        Mtllst mttab;
        TimeValue ParticleLife(TimeValue t, int i);
        int Display(TimeValue t, INode* inode, ViewExp *vpt, int flags);
        int HitTest(TimeValue t, INode *inode, int type, int crossing, 
            int flags, 
        IPoint2 *p, ViewExp *vpt);
        TimeValue dispt;
    };


//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
static Class_ID PArray_CLASS_ID(0xe3c25b5, 0x109d1659);

#define PBPARR_DISTRIBUTION     0
#define PBPARR_EMITTERCOUNT     1
#define PBPARR_SPEED            2
#define PBPARR_SPEEDVAR         3
#define PBPARR_ANGLEDIV         4

#define PBPARR_BIRTHMETHOD      5
#define PBPARR_PBIRTHRATE       6
#define PBPARR_PTOTALNUMBER     7
#define PBPARR_EMITSTART        8
#define PBPARR_EMITSTOP         9
#define PBPARR_DISPUNTIL        10
#define PBPARR_LIFE             11
#define PBPARR_LIFEVAR          12
#define PBPARR_SUBFRAMEMOVE     13
#define PBPARR_SUBFRAMETIME     14
#define PBPARR_SIZE             15
#define PBPARR_SIZEVAR          16
#define PBPARR_GROWTIME         17
#define PBPARR_FADETIME         18
#define PBPARR_RNDSEED          19
#define PBPARR_EMITRWID         20
#define PBPARR_EMITRHID         21

#define PBPARR_PARTICLECLASS    22
#define PBPARR_PARTICLETYPE     23
#define PBPARR_METATENSION      24
#define PBPARR_METATENSIONVAR   25
#define PBPARR_METACOURSE       26
#define PBPARR_METAAUTOCOARSE   27
#define PBPARR_FRAGTHICKNESS    28
#define PBPARR_FRAGMETHOD       29
#define PBPARR_FRAGCOUNT        30
#define PBPARR_SMOOTHANG        31
#define PBPARR_USESUBTREE       32
#define PBPARR_ANIMATIONOFFSET  33
#define PBPARR_OFFSETAMOUNT     34
#define PBPARR_VIEWPORTSHOWS    35
#define PBPARR_DISPLAYPORTION   36
#define PBPARR_MAPPINGTYPE      37
#define PBPARR_MAPPINGTIME      38
#define PBPARR_MAPPINGDIST      39
#define PBPARR_CUSTOMMATERIAL   40
#define PBPARR_EMAT             41
#define PBPARR_BMAT             42
#define PBPARR_FMAT             43

#define PBPARR_SPINTIME         44
#define PBPARR_SPINTIMEVAR      45
#define PBPARR_SPINPHASE        46
#define PBPARR_SPINPHASEVAR     47
#define PBPARR_SPINAXISTYPE     48
#define PBPARR_SPINAXISX        49
#define PBPARR_SPINAXISY        50
#define PBPARR_SPINAXISZ        51
#define PBPARR_SPINAXISVAR      52

#define PBPARR_EMITVINFL        53
#define PBPARR_EMITVMULT        54
#define PBPARR_EMITVMULTVAR     55

#define PBPARR_BUBLAMP          56
#define PBPARR_BUBLAMPVAR       57
#define PBPARR_BUBLPER          58
#define PBPARR_BUBLPERVAR       59
#define PBPARR_BUBLPHAS         60
#define PBPARR_BUBLPHASVAR      61

#define PBPARR_STRETCH          62

#define PBPARR_SPAWNTYPE        63
#define PBPARR_SPAWNGENS        64
#define PBPARR_SPAWNCOUNT       65
#define PBPARR_SPAWNDIRCHAOS    66
#define PBPARR_SPAWNSPEEDCHAOS  67
#define PBPARR_SPAWNSPEEDSIGN   68
#define PBPARR_SPAWNINHERITV    69
#define PBPARR_SPAWNSCALECHAOS  70
#define PBPARR_SPAWNSCALESIGN   71
#define PBPARR_SPAWNLIFEVLUE    72
#define PBPARR_SPAWNSPEEDFIXED  73
#define PBPARR_SPAWNSCALEFIXED  74
#define PBPARR_METACOURSEV          75
#define PBPARR_SUBFRAMEROT          76
#define PBPARR_SPAWNPERCENT         77
#define PBPARR_SPAWNMULTVAR         78
#define PBPARR_PANOTDRAFT           79
#define PBPARR_USESELECTED              80
#define PBPARR_PASPAWNDIEAFTER          81
#define PBPARR_PASPAWNDIEAFTERVAR       82
    
#define PBPARR_PAIPCOLLIDE_ON           83
#define PBPARR_PAIPCOLLIDE_STEPS        84
#define PBPARR_PAIPCOLLIDE_BOUNCE       85
#define PBPARR_PAIPCOLLIDE_BOUNCEVAR    86

typedef struct{
 float Vsz,Ts,Ts0,LamTs,A,LamA,To;
 float M,Dis,Fo,Inf,Mltvar,pvar;
 int themtl,showframe,gennum,frommesh,SpVar;
 TimeValue L,DL,persist;
 MtlID pmtl;
 Point3 wbb[8];
 Point3 V,Ve,W,RV,tv,start;
} SavePt;

typedef struct {
 Point3 Axis;
 TimeValue persist;
 float axisvar,div,pvar; 
 int axisentered;
}VelDir2;

typedef struct {
 float Size,VSz,VSpin,Phase,VPhase;
 float bstr,bstrvar,Speed,VSpeed;
 float ToAmp,VToAmp;
 float ToPhase,VToPhase,VToPeriod;
 TimeValue Spin,ToPeriod,Life,Vl;
} VelDir;

class PickOperand;
class PArrayParticle;
class PArrayParticleDraw : public CustomParticleDisplay {
    public:
//      float size,VSz,
        BOOL firstpart;
        PArrayParticle *obj;
        int disptype,ptype,bb,anifr,anioff;
        boxlst *bboxpt;
        TimeValue t;
        InDirInfo indir;

        PArrayParticleDraw() {obj=NULL;}
        BOOL DrawParticle(GraphicsWindow *gw,ParticleSys &parts,int i);
    };
typedef struct{
float M,Vsz;
Point3 Ve,vel,pos;
Point3 wbb[8];
}CacheDataType;

class PArrayParticle : public SimpleParticle, IParamArray {
    public:
        PArrayParticleDraw thePArrayDraw;
        PArrayParticle();
        ~PArrayParticle();
        static IParamMap *pmapParam;
        static IParamMap *pmapPGen;
        static IParamMap *pmapPType;
        static IParamMap *pmapPSpin;
        static IParamMap *pmapEmitV;
        static IParamMap *pmapBubl;
        static IParamMap *pmapSpawn;
        int stepSize,size,oldtvnum,lastrnd,emitrnd;
        static custsettings;
        BOOL cancelled,wasmulti,storernd;
        static BOOL creating;
        BOOL fromgeom;
        INode *distnode,*custnode,*cnode;
        CacheDataType *storefrag;
        TSTR distname,custname;
        ULONG dflags;
        int fragflags;
        BOOL doTVs;
        static AName *NameLst;
        static HWND hParams2,hptype,hgen,hparam,hrot,hbubl,spawn;
        static PickOperand pickCB;
        static ICustEdit *custCtrlEdit;
        Mtl *origmtl;

        BOOL GenerateNotGeom(TimeValue t,TimeValue lastt,int c,
            int counter,INode *distnode,int type,Matrix3 tm,Matrix3 nxttm);
        void GetInfoFromObject(float thick,int *c,INode *distnode,
            TimeValue t,TimeValue lastt);
        void GetLocalBoundBox(TimeValue t, INode *inode,ViewExp* vpt,  
            Box3& box); 
        void GetWorldBoundBox(TimeValue t, INode *inode, ViewExp* vpt, 
            Box3& box);
        void RendGeom(Mesh *pm,Matrix3 itm,int maxmtl,int maptype,
            BOOL eitmtl,float mval,PArrayParticleDraw thePArrayDraw,
            TVFace defface,BOOL notrend);

        Tab<int> nmtls;
        void DoSpawn(int j,int spmult,SpawnVars spvars,
            TimeValue lvar,BOOL emits,int &oldcnt);
        void SetUpList();
        void AddToList(INode *newnode,int i,BOOL add);
        void DeleteFromList(int nnum,BOOL all);
        Tab<INode*> nlist;
        Tab<int> llist;
        int deftime;
        int maincount;
        int NumRefs() {return BASER+nlist.Count();}
        RefTargetHandle GetReference(int i);
        void SetReference(int i, RefTargetHandle rtarg);        
        RefResult NotifyRefChanged( Interval changeInt,
            RefTargetHandle hTarget, 
           PartID& partID, RefMessage message);
        void SetUpLifeList();
        void AddToLifeList(int newlife);
        void DeleteFromLifeList(int nnum);
        void ShowName(int dist);
        int CountLive();
        int rcounter,vcounter;
        oldipc lc;
        static IObjParam *ip;
        CreateMouseCallBack* GetCreateMouseCallBack() {return NULL;}

        void BeginEditParams( IObjParam *ip, ULONG flags,Animatable *prev);
        void EndEditParams( IObjParam *ip, ULONG flags,Animatable *next);
        TimeValue ParticleLife(TimeValue t, int i);
        // Animatable methods       
        void DeleteThis() {delete this;}
        IOResult Load(ILoad *iload);
        IOResult Save(ISave *isave);
        void MapKeys(TimeMap *map,DWORD flags);
        int RenderBegin(TimeValue t, ULONG flags);      
        int RenderEnd(TimeValue t);
        
        // From SimpleParticle
        void BuildEmitter(TimeValue t, Mesh& amesh);
        Interval GetValidity(TimeValue t);      
        void InvalidateUI();
        BOOL EmitterVisible();      
        MarkerType GetMarkerType(); 
        SavePt *sdata;
        Mesh *pmesh;
        // From BaseObject
        TCHAR *GetObjectName();
        void BirthParticle(INode *node,TimeValue bt,int index,
            VelDir2 *ptvel2,VelDir ptvel,Matrix3 tmnxt);
        BOOL ComputeParticleStart(TimeValue t0,TimeValue lastt,
            INode *node,int c);
        int IsInstanceDependent() {return 1;}

        // From GeomObject
        Mesh* GetRenderMesh(TimeValue t, INode *inode, 
            View& view, BOOL& needDelete);

        // Animatable methods       
        Class_ID ClassID() {return PArray_CLASS_ID;} 

        // From ref
        RefTargetHandle Clone(RemapDir& remap = NoRemap());     

        // From Simple Particle
        void UpdateParticles(TimeValue t,INode *node);
        ParamDimension *GetParameterDim(int pbIndex);
        TSTR GetParameterName(int pbIndex);
        void GetFilename(TCHAR *filename);
        void SetupTargetList();
        int SaveSettings(int overwrite,TCHAR *newname);
        int GetSettings(int setnum,TCHAR *newname);
        int RemSettings(int setnum,TCHAR *newname);
        Point3 ParticlePosition(TimeValue t,int i);
        Point3 ParticleVelocity(TimeValue t,int i);     
        float ParticleSize(TimeValue t,int i);
        int ParticleCenter(TimeValue t,int i);

        Mesh *cmesh,*dispmesh;
        Box3 *cmbb;
        Point3 boxcenter;
        int CustMtls;
        TimeLst times;
        void GetTimes(TimeLst &times,TimeValue t,int anifr,int ltype,
            int fragflags);
        void TreeDoGroup(INode *node,Matrix3 tspace,Mesh *cmesh,Box3 *cmbb,
            int *numV,int *numF,int *tvnum,int *ismapped,TimeValue t,
            int subtree,int custmtl);
        void CheckTree(INode *node,Matrix3 tspace,Mesh *cmesh,Box3 *cmbb,
            int *numV,int *numF,int *tvnum,int *ismapped,TimeValue t,
            int subtree,int custmtl);
        void GetMesh(TimeValue t,int subtree,int custmtl,int fragflags);
        void GetNextBB(INode *node,int subtree,int *count,int *tabmax,
            Point3 boxcenter,TimeValue t,int tcount,INode *onode);
        void DoGroupBB(INode *node,int subtree,int *count,int *tabmax,
            Point3 boxcenter,TimeValue t,int tcount,INode *onode);
        void GetallBB(INode *custnode,int subtree,TimeValue t,int fragflags);
        void AssignMtl(INode *node,INode *topnode,int subtree,
            TimeValue t,int fragflags);
        void DoGroupMtls(INode *node,int subtree,int *numsubs,
            int *numtabs,int *tabmax,TimeValue t);
        void RetrieveMtls(INode *node,int subtree,int *numsubs,
            int *numtabs,int *tabmax,TimeValue t);
        void GetSubs(INode *node,INode *topnode,int subtree,TimeValue t,
            int fragflags);
        void CntDoGroupMtls(INode *node,int subtree,int *numsubs,
            int *numtabs,int *tabmax,TimeValue t);
        void CntRetrieveMtls(INode *node,int subtree,int *numsubs,
            int *numtabs,int *tabmax,TimeValue t);
        BOOL backpatch;
        Mtllst mttab;
        int Display(TimeValue t, INode* inode, ViewExp *vpt, int flags);
        int HitTest(TimeValue t, INode *inode, int type, 
            int crossing, int flags, 
        IPoint2 *p, ViewExp *vpt);
        TimeValue dispt;
        void MovePart(int j,TimeValue dt,BOOL fullframe,int tpf);
        void ResetSystem(TimeValue t,BOOL full=TRUE);
    };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

#define PB_BOUNCE   0
#define PB_WIDTH    1
#define PB_HEIGHT   2

class DeflectObject : public SimpleWSMObject {  
    public:     
        static IParamMap *pmapParam;
        static IObjParam *ip;
        static HWND hSot;
                    
        DeflectObject();

        // From Animatable      
        void DeleteThis() {delete this;}        
        void BeginEditParams( IObjParam  *ip, ULONG flags,Animatable *prev);
        void EndEditParams( IObjParam *ip, ULONG flags,Animatable *next);
        Class_ID ClassID() {return Class_ID(DEFLECTOBJECT_CLASS_ID,0);}     
        RefTargetHandle Clone(RemapDir& remap = NoRemap());
        TCHAR *GetObjectName();
                
        // from object      
        CreateMouseCallBack* GetCreateMouseCallBack();      
        
        // From SimpleWSMObject     
        void InvalidateUI();        
        void BuildMesh(TimeValue t);
        ParamDimension *GetParameterDim(int pbIndex);
        TSTR GetParameterName(int pbIndex);     
        
        // From WSMObject
        Modifier *CreateWSMMod(INode *node);        
    };

class DeflectorField : public CollisionObject {
    public:     
        DeflectObject *obj;
        INode *node;
        Matrix3 tm, invtm;
        Interval tmValid;       
        BOOL CheckCollision(TimeValue t,Point3 &pos, Point3 &vel, 
            float dt, int index, float *ct,BOOL UpdatePastCollide);
        Object *GetSWObject();
    };

class DeflectMod : public SimpleWSMMod {
    public:             
        DeflectorField deflect;

        DeflectMod() {}
        DeflectMod(INode *node,DeflectObject *obj);     

        // From Animatable
        void GetClassName(TSTR& s);
        SClass_ID SuperClassID() {return WSM_CLASS_ID;}
        void DeleteThis() {delete this;}
        Class_ID ClassID() { return Class_ID(DEFLECTMOD_CLASS_ID,0);}
        RefTargetHandle Clone(RemapDir& remap = NoRemap());
        TCHAR *GetObjectName();

        void ModifyObject(TimeValue t, ModContext &mc, 
            ObjectState *os, INode *node);

        // From SimpleWSMMod        
        Interval GetValidity(TimeValue t);      
        Deformer& GetDeformer(TimeValue t,ModContext &mc,
            Matrix3& mat,Matrix3& invmat);
    };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

static Class_ID SPHEREDEF_CLASS_ID(0x6cbd289d, 0x3fef6656);
static Class_ID SPHEREDEFMOD_CLASS_ID(0x5cdf4181, 0x4c5b42f9);


#define PB_BOUNCE    0
#define PB_BVAR      1
#define PB_CHAOS     2
#define PB_RADIUS    3
#define PB_VELOCITY  4


class SphereDefObject : public SimpleWSMObject {    
    public:     
        static IParamMap *pmapParam;
        static IObjParam *ip;
        static HWND hSot;
        int lastrnd;
        TimeValue t;
                    
        SphereDefObject();

        // From Animatable      
        void DeleteThis() {delete this;}        
        void BeginEditParams( IObjParam  *ip, ULONG flags,Animatable *prev);
        void EndEditParams( IObjParam *ip, ULONG flags,Animatable *next);
        Class_ID ClassID() {return SPHEREDEF_CLASS_ID;}     
        RefTargetHandle Clone(RemapDir& remap = NoRemap());
        TCHAR *GetObjectName();
                
        // from object      
        CreateMouseCallBack* GetCreateMouseCallBack();      
        
        // From SimpleWSMObject     
        void InvalidateUI();        
        void BuildMesh(TimeValue t);
        ParamDimension *GetParameterDim(int pbIndex);
        TSTR GetParameterName(int pbIndex);     
        
        // From WSMObject
        Modifier *CreateWSMMod(INode *node);        
    };

class SphereDeflectorField : public CollisionObject {
    public:     
        SphereDefObject *obj;
        INode *node;
        Matrix3 tm, invtm,tp;
        Interval tmValid;
        Point3 Vc,Vcp;
        BOOL CheckCollision(TimeValue t,Point3 &pos, Point3 &vel, 
            float dt, int index,float *ct,BOOL UpdatePastCollide);
        Object *GetSWObject();
    };

class SphereDeflectMod : public SimpleWSMMod {
    public:             
        SphereDeflectorField deflect;

        SphereDeflectMod() {}
        SphereDeflectMod(INode *node,SphereDefObject *obj);     

        // From Animatable
        void GetClassName(TSTR& s);
        SClass_ID SuperClassID() {return WSM_CLASS_ID;}
        void DeleteThis() {delete this;}
        Class_ID ClassID() { return SPHEREDEFMOD_CLASS_ID;}
        RefTargetHandle Clone(RemapDir& remap = NoRemap());
        TCHAR *GetObjectName();

        void ModifyObject(TimeValue t, ModContext &mc, 
            ObjectState *os, INode *node);

        // From SimpleWSMMod        
        Interval GetValidity(TimeValue t);      
        Deformer& GetDeformer(TimeValue t,ModContext &mc,
            Matrix3& mat,Matrix3& invmat);
    };


//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

static Class_ID UNIDEF_CLASS_ID(0x28497b68, 0);
static Class_ID UNIDEFMOD_CLASS_ID(0x4d456b2d, 0);

#define PBUDEF_BOUNCE    0
#define PBUDEF_BVAR      1
#define PBUDEF_CHAOS     2
#define PBUDEF_RADIUS    3
#define PBUDEF_FRICTION  4
#define PBUDEF_VELOCITY  5

class VNormal {
    public:
        Point3 norm;
        DWORD smooth;
        VNormal *next;
        BOOL init;

        VNormal() {smooth=0;next=NULL;init=FALSE;norm=Point3(0,0,0);}
        VNormal(Point3 &n,DWORD s) {next=NULL;init=TRUE;norm=n;smooth=s;}
        ~VNormal() {delete next;}
        void AddNormal(Point3 &n,DWORD s);
        Point3 &GetNormal(DWORD s);
        void Normalize();
    };

class UniPickOperand;

class UniDefObject : public SimpleWSMObject {   
    public:     
        static IParamMap *pmapParam;
        static IObjParam *ip;
        static HWND hSot;
        static HWND hParams;
                    
        INode *custnode;
        int lastrnd;
        TimeValue t;
        TSTR custname;
        UniDefObject();
        ~UniDefObject();
        Mesh *dmesh;
        int nv,nf;
        VNormal *vnorms;
        Point3 *fnorms;
        Matrix3 tm,ptm,invtm,tmNoTrans,invtmNoTrans;
        Interval tmValid,mValid;
        Point3 dvel;

        static BOOL creating;
        static UniPickOperand pickCB;

        void ShowName();
        // From Animatable      
        void DeleteThis() {delete this;}        
        void BeginEditParams( IObjParam  *ip, ULONG flags,Animatable *prev);
        void EndEditParams( IObjParam *ip, ULONG flags,Animatable *next);
        Class_ID ClassID() {return UNIDEF_CLASS_ID;}        
        RefTargetHandle Clone(RemapDir& remap = NoRemap());
        TCHAR *GetObjectName();
                
        // from object      
        CreateMouseCallBack* GetCreateMouseCallBack() {return NULL;}
        
        // From SimpleWSMObject     
        void InvalidateUI();        
        void BuildMesh(TimeValue t);
        ParamDimension *GetParameterDim(int pbIndex);
        TSTR GetParameterName(int pbIndex);     
        
        IOResult Save(ISave *isave);
        IOResult Load(ILoad *iload);
        // From WSMObject
        Modifier *CreateWSMMod(INode *node);        
        int NumRefs() {return 2;}
        RefTargetHandle GetReference(int i);
        void SetReference(int i, RefTargetHandle rtarg);        
        RefResult NotifyRefChanged( Interval changeInt,
            RefTargetHandle hTarget, 
           PartID& partID, RefMessage message);
    };

class UniDeflectorField : public CollisionObject {
    public:     
        UniDefObject *obj;
        INode *node;
        int badmesh;
        BOOL CheckCollision(TimeValue t,Point3 &pos, Point3 &vel, 
            float dt, int index,float *ct,BOOL UpdatePastCollide);;
        Object *GetSWObject();
    };

class UniDeflectMod : public SimpleWSMMod {
    public:             
        UniDeflectorField deflect;

        UniDeflectMod() {}
        UniDeflectMod(INode *node,UniDefObject *obj);   


        // From Animatable
        void GetClassName(TSTR& s);
        SClass_ID SuperClassID() {return WSM_CLASS_ID;}
        void DeleteThis() {delete this;}
        Class_ID ClassID() { return UNIDEFMOD_CLASS_ID;}
        RefTargetHandle Clone(RemapDir& remap = NoRemap());
        TCHAR *GetObjectName();

        void ModifyObject(TimeValue t, ModContext &mc, ObjectState *os, 
            INode *node);

        // From SimpleWSMMod        
        Interval GetValidity(TimeValue t);      
        Deformer& GetDeformer(TimeValue t,ModContext &mc,Matrix3& mat,
            Matrix3& invmat);
    };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

#define PB_STRENGTH     0
#define PB_DECAY        1
#define PB_TYPE         2
#define PB_DISPLENGTH   3
#define PB_HOOPSON      4

class ForceObject : public SimpleWSMObject {    
    public:     
        static IParamMap *pmapParam;
        static IObjParam *ip;
        static HWND hSot;
                    
        ForceObject() {}
        BOOL SupportsDynamics() {return TRUE;}

        // From Animatable      
        void DeleteThis() {delete this;}        
        void BeginEditParams( IObjParam  *ip, ULONG flags,Animatable *prev );
        void EndEditParams( IObjParam *ip, ULONG flags,Animatable *next);
                
        // from object      
        CreateMouseCallBack* GetCreateMouseCallBack();      
        
        // From SimpleWSMObject     
        void InvalidateUI();        
        void BuildMesh(TimeValue t);

        virtual int DialogID()=0;
        virtual ParamUIDesc *UIDesc()=0;
        virtual int UIDescLength()=0;
        int Display(TimeValue t, INode* inode, ViewExp *vpt, int flags);
        void GetWorldBoundBox(TimeValue t, INode* inode, 
            ViewExp* vpt, Box3& box );
    };

class GravityObject : public ForceObject {  
    public:                                 
        GravityObject();        

        // From Animatable      
        void DeleteThis() {delete this;}        
        Class_ID ClassID() {return Class_ID(GRAVITYOBJECT_CLASS_ID,0);}     
        RefTargetHandle Clone(RemapDir& remap = NoRemap());
        TCHAR *GetObjectName();
                        
        // From WSMObject
        Modifier *CreateWSMMod(INode *node);
        ForceField *GetForceField(INode *node);

        // From SimpleWSMObject             
        ParamDimension *GetParameterDim(int pbIndex);
        TSTR GetParameterName(int pbIndex);

        int DialogID();
        ParamUIDesc *UIDesc();
        int UIDescLength();

        // from ref
        IOResult Load(ILoad *iload);


    };

class GravityMod;

class GravityField : public ForceField {
    public:
        GravityObject *obj;
        INode *node;
        Matrix3 tm;
        Interval tmValid;
        Point3 force;
        Interval fValid;
        int type;
        Point3 Force(TimeValue t,const Point3 &pos, 
            const Point3 &vel,int index);
        void DeleteThis() {delete this;} // RB 5/12/99
    };

class GravityMod : public SimpleWSMMod {
    public:             
        GravityField force;

        GravityMod() {}
        GravityMod(INode *node,GravityObject *obj);     

        // From Animatable
        void GetClassName(TSTR& s);
        SClass_ID SuperClassID() {return WSM_CLASS_ID;}
        void DeleteThis() {delete this;}
        Class_ID ClassID() { return Class_ID(GRAVITYMOD_CLASS_ID,0);}
        RefTargetHandle Clone(RemapDir& remap = NoRemap());
        TCHAR *GetObjectName();

        void ModifyObject(TimeValue t, ModContext &mc, 
            ObjectState *os, INode *node);

        // From SimpleWSMMod        
        Interval GetValidity(TimeValue t);      
        Deformer& GetDeformer(TimeValue t,ModContext &mc,
            Matrix3& mat,Matrix3& invmat);
    };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

static Class_ID PBOMB_CLASS_ID(0x4c200df3, 0x1a347a77);
static Class_ID PBOMBMOD_CLASS_ID(0xc0609ea, 0x1300b3d);

#define PBOMB_SYMMETRY          0
#define PBOMB_CHAOS         1
#define PBOMB_STARTTIME     2
#define PBOMB_LASTSFOR          3
#define PBOMB_DELTA_V           4 
#define PBOMB_DECAY         5
#define PBOMB_DECAYTYPE     6
#define PBOMB_ICONSIZE          7
#define PBOMB_RANGEON           8

class PBombObject : public SimpleWSMObject {    
    public:                                 
        PBombObject();      
        static IParamMap *pmapParam;
        static IObjParam *ip;
        static HWND hSot;
        ForceField *GetForceField(INode *node);
        BOOL SupportsDynamics() {return TRUE;}
        IOResult Load(ILoad *iload);

        // From Animatable      
        void BeginEditParams( IObjParam  *ip, ULONG flags,Animatable *prev );
        void EndEditParams( IObjParam *ip, ULONG flags,Animatable *next);
        void MapKeys(TimeMap *map,DWORD flags);
                
        // from object      
        CreateMouseCallBack* GetCreateMouseCallBack();      
        
        // From SimpleWSMObject     
        void InvalidateUI();        
        // From Animatable      
        void DeleteThis() {delete this;}        
        Class_ID ClassID() {return PBOMB_CLASS_ID;}     
        RefTargetHandle Clone(RemapDir& remap = NoRemap());
        TCHAR *GetObjectName();
                        
        // From WSMObject
        Modifier *CreateWSMMod(INode *node);
        
        // From SimpleWSMObject             
        ParamDimension *GetParameterDim(int pbIndex);
        TSTR GetParameterName(int pbIndex);
        void BuildMesh(TimeValue t);
        int Display(TimeValue t, INode* inode, ViewExp *vpt, int flags);

        int DialogID();
        ParamUIDesc *UIDesc();
        int UIDescLength();
        TSTR UIStrName();
        void GetWorldBoundBox(TimeValue t, INode* inode, 
            ViewExp* vpt, Box3& box );
    };

class PBombMod;

class PBombField : public ForceField {
    public:
        PBombObject *obj;
        TimeValue dtsq,dt;
        INode *node;
        int count;
        Matrix3 tm,invtm;
        Interval tmValid;
        Point3 force;
        Interval fValid;
        Point3 Force(TimeValue t,const Point3 &pos, 
            const Point3 &vel, int index);
    };

class PBombMod : public SimpleWSMMod {
    public:             
        PBombField force;
        int seed;

        PBombMod() {}
        PBombMod(INode *node,PBombObject *obj);     
        // From Animatable
        void GetClassName(TSTR& s);
        SClass_ID SuperClassID() {return WSM_CLASS_ID;}
        void DeleteThis() {delete this;}
        Class_ID ClassID() { return PBOMBMOD_CLASS_ID;}
        RefTargetHandle Clone(RemapDir& remap = NoRemap());
        TCHAR *GetObjectName();

        void ModifyObject(TimeValue t, ModContext &mc, ObjectState *os, 
            INode *node);

        // From SimpleWSMMod        
        Interval GetValidity(TimeValue t);      
        Deformer& GetDeformer(TimeValue t,ModContext &mc,
            Matrix3& mat,Matrix3& invmat);
    };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

#define STDMTL_ADD_TRANSP   (1<<0)
#define STDMTL_FALLOFF_OUT  (1<<1)
#define STDMTL_WIRE         (1<<2)
#define STDMTL_2SIDE        (1<<3)
#define STDMTL_SOFTEN       (1<<4)
#define STDMTL_FILT_TRANSP  (1<<5)
#define STDMTL_WIRE_UNITS   (1<<6)
#define STDMTL_LOCK_AD      (1<<8)
#define STDMTL_LOCK_DS      (1<<9)
#define STDMTL_UNUSED1      (1<<10)
#define STDMTL_LOCK_ADTEX   (1<<11)
#define STDMTL_FACEMAP      (1<<12)
#define STDMTL_OLDSPEC      (1<<13)
#define STDMTL_SSAMP_ON     (1<<14)
#define STDMTL_COLOR_SI     (1<<15)
#define STDMTL_FACETED      (1<<16)

// IDs for all the ParamBlocks and their parameters.  
// One block UI per rollout.
enum { std2_shader, std2_extended, std2_sampling, std_maps, 
std2_dynamics, };  // pblock IDs
// std2_shader param IDs
enum 
{ 
    std2_shader_type, std2_wire, std2_two_sided, std2_face_map, std2_faceted,
    std2_shader_by_name,  // virtual param for accessing shader type by name
};
// std2_extended param IDs
enum 
{ 
    std2_opacity_type, std2_opacity, std2_filter_color, std2_ep_filter_map,
    std2_falloff_type, std2_falloff_amnt, 
    std2_ior,
    std2_wire_size, std2_wire_units,
    std2_apply_refl_dimming, std2_dim_lvl, std2_refl_lvl,
};

// std2_sampling param IDs
enum 
{ 
    std2_ssampler, std2_ssampler_qual, std2_ssampler_enable, 
        std2_ssampler_adapt_on, std2_ssampler_adapt_threshold, 
        std2_ssampler_advanced,
        std2_ssampler_subsample_tex_on, std2_ssampler_by_name, 
        std2_ssampler_param0, std2_ssampler_param1,
};
// std_maps param IDs
enum 
{
    std2_map_enables, std2_maps, std2_map_amnts, std2_mp_ad_texlock, 
};
// std2_dynamics param IDs
enum 
{
    std2_bounce, std2_static_friction, std2_sliding_friction,
};


// paramblock2 block and parameter IDs for the standard shaders
// NB these are duplicated in shaders/stdShaders.cpp...
enum { shdr_params, };
// shdr_params param IDs
enum 
{ 
    shdr_ambient, shdr_diffuse, shdr_specular,
    shdr_ad_texlock, shdr_ad_lock, shdr_ds_lock, 
    shdr_use_self_illum_color, shdr_self_illum_amnt, shdr_self_illum_color, 
    shdr_spec_lvl, shdr_glossiness, shdr_soften,
};

#define NUM_REFS        9
#define SHADER_REF      2
#define NUM_SUB_ANIMS   5

class ShaderParamDlg;

class StdMtl2 : public StdMat2 {
    // Animatable parameters
    public:
        // current UI if open
        static ShaderParamDlg* pShaderDlg;
        static IAutoMParamDlg* masterDlg;
        static IAutoMParamDlg* texmapDlg;
        static IAutoMParamDlg* extendedDlg;
        static IAutoMParamDlg* samplingDlg;
        static HWND            curHwmEdit;
        static IMtlParams*     curImp;
        static Tab<ClassDesc*> shaderList;
        static Tab<ClassDesc*> samplerList;

        IParamBlock *old_pblock;    // ref 0, for old version loading
        Texmaps* maps;              // ref 1
        Interval ivalid;
        ULONG flags;
        int shaderId;
        Shader *pShader;            // ref 2
        // new PB2 paramblocks, one per rollout
        IParamBlock2 *pb_shader;    // ref 3, 4, ...
        IParamBlock2 *pb_extended;  
        IParamBlock2 *pb_sampling;  
        IParamBlock2 *pb_maps;  
        IParamBlock2 *pb_dynamics;  

        Color filter;
        float opacity;  
        float opfall;
        float wireSize;
        float ioRefract;
        float dimIntens;
        float dimMult;
        BOOL dimReflect;

        // sampling 
        int samplerId;
        Sampler* pixelSampler;  // ref 8

        // composite of shader/mtl channel types
        int channelTypes[ STD2_NMAX_TEXMAPS ];
        int stdIDToChannel[ N_ID_CHANNELS ];

        // experiment: override filter
        BOOL    filterOverrideOn;
        float   filterSz;

        void SetFlag(ULONG f, ULONG val);
        void EnableMap(int i, BOOL onoff);
        BOOL IsMapEnabled(int i) { return (*maps)[i].mapOn; }
        BOOL KeyAtTime(int id,TimeValue t) 
        { return (id == OPACITY_PARAM) ? 
        pb_extended->KeyFrameAtTime(std2_opacity, t) : FALSE; }
        BOOL AmtKeyAtTime(int i, TimeValue t);
        int  GetMapState( int indx ); 
        TSTR  GetMapName( int indx ); 
        void SyncADTexLock( BOOL lockOn );

        // from StdMat
        // these set Approximate colors into the plug in shader
        BOOL IsSelfIllumColorOn();
        void SetSelfIllumColorOn( BOOL on );
        void SetSelfIllumColor(Color c, TimeValue t);       
        void SetAmbient(Color c, TimeValue t);      
        void SetDiffuse(Color c, TimeValue t);      
        void SetSpecular(Color c, TimeValue t);
        void SetShininess(float v, TimeValue t);        
        void SetShinStr(float v, TimeValue t);      
        void SetSelfIllum(float v, TimeValue t);    
        void SetSoften(BOOL onoff) { SetFlag(STDMTL_SOFTEN,onoff); }
        
        void SetTexmapAmt(int imap, float amt, TimeValue t);
        void LockAmbDiffTex(BOOL onoff) 
        { SetFlag(STDMTL_LOCK_ADTEX,onoff); }

        void SetWire(BOOL onoff)
        { pb_shader->SetValue(std2_wire,0, (onoff!=0) ); }
        void SetWireSize(float s, TimeValue t);
        void SetWireUnits(BOOL onoff) 
        { pb_extended->SetValue(std2_wire_units,0, (onoff!=0) ); } 
        
        void SetFaceMap(BOOL onoff) 
        { pb_shader->SetValue(std2_face_map,0, (onoff!=0) ); } 
        void SetTwoSided(BOOL onoff) 
        { pb_shader->SetValue(std2_two_sided,0, (onoff!=0) ); }
        void SetFalloffOut(BOOL outOn) 
        { pb_extended->SetValue(std2_falloff_type,0, (outOn!=0) ); } 
        void SetTransparencyType(int type);

        void SetFilter(Color c, TimeValue t);
        void SetOpacity(float v, TimeValue t);      
        void SetOpacFalloff(float v, TimeValue t);      
        void SetIOR(float v, TimeValue t);
        void SetDimIntens(float v, TimeValue t);
        void SetDimMult(float v, TimeValue t);
        
        int GetFlag(ULONG f) { return (flags&f)?1:0; }

        // >>>Shaders

        // these 3 internal only
        void SetShaderIndx( long shaderId, BOOL update=TRUE );
        long GetShaderIndx(){ return shaderId; }
        void SetShader( Shader* pNewShader );
        void ShuffleTexMaps( Shader* newShader, Shader* oldShader );
        void ShuffleShaderParams( Shader* newShader, Shader* oldShader );

        Shader* GetShader(){ return pShader; }
        void SwitchShader(Shader* pNewShader, BOOL loadDlg = FALSE);
        void SwitchShader(ClassDesc* pNewCD);
        BOOL SwitchShader(Class_ID shaderId);
        int FindShader( Class_ID& findId, ClassDesc** ppCD=NULL );
        BOOL IsShaderInUI() 
        { return pb_shader && pb_shader->GetMap() && 
        pShader && pShader->GetParamDlg(); }

        static void StdMtl2::LoadShaderList();
        static int StdMtl2::NumShaders();
        static ClassDesc* StdMtl2::GetShaderCD(int i);
        static void StdMtl2::LoadSamplerList();
        static int StdMtl2::NumSamplers();
        static ClassDesc* StdMtl2::GetSamplerCD(int i);

        BOOL IsFaceted(){ return GetFlag(STDMTL_FACETED); }
        void SetFaceted( BOOL on )
        { pb_shader->SetValue(std2_faceted,0, (on!=0) ); }

        // These utilitys provide R2.5 shaders, ONLY used for Translators
        // Does not & will not work for plug-in shaders
        void SetShading(int s);
        int GetShading();

        // from Mtl
        Color GetAmbient(int mtlNum=0, BOOL backFace=FALSE);        
        Color GetDiffuse(int mtlNum=0, BOOL backFace=FALSE);        
        Color GetSpecular(int mtlNum=0, BOOL backFace=FALSE);
        float GetShininess(int mtlNum=0, BOOL backFace=FALSE);  
        float GetShinStr(int mtlNum=0, BOOL backFace=FALSE) ;
        float GetXParency(int mtlNum=0, BOOL backFace=FALSE) 
        { if(opacity>0.9f && opfall>0.0f) return 0.1f; return 1.0f-opacity; }
        float WireSize(int mtlNum=0, BOOL backFace=FALSE) 
        { return wireSize; }

        // >>>> Self Illumination 
        float GetSelfIllum(int mtlNum, BOOL backFace) ;
        BOOL  GetSelfIllumColorOn(int mtlNum, BOOL backFace);
        Color GetSelfIllumColor(int mtlNum, BOOL backFace);
        
        // >>>> sampling
        void SetSamplingOn( BOOL on )
        {   
            pb_sampling->SetValue(std2_ssampler_enable, 0, on!=0 );
        }   
        BOOL GetSamplingOn()
        {   Interval iv; 
            BOOL on;
            pb_sampling->GetValue(std2_ssampler_enable, 0, on, iv );
            return on;
        }   
        void SetSamplingQuality( float quality )
        {    
            pb_sampling->SetValue(std2_ssampler_qual, 0, quality );
        }   
        float GetSamplingQuality()
        {   Interval iv; 
            float q;
            pb_sampling->GetValue(std2_ssampler_qual, 0, q, iv );
            return q;
        }

        void SwitchSampler(ClassDesc* pNewCD);
        void SwitchSampler(Sampler* pNewSampler);
        BOOL SwitchSampler(Class_ID samplerId);
        int FindSampler( Class_ID findId, ClassDesc** pNewCD=NULL );
        Sampler * GetPixelSampler(int mtlNum=0, BOOL backFace=FALSE)
        {  return pixelSampler; }   

        // these 2 internal only
        void SetSamplerIndx( long indx, BOOL update=TRUE );
        long  GetSamplerIndx(){ return samplerId; }
        void SetPixelSampler( Sampler * sampler );

        // Dynamics properties
        float GetDynamicsProperty(TimeValue t, int mtlNum, int propID);
        void SetDynamicsProperty(TimeValue t, int mtlNum, 
            int propID, float value);

        // from StdMat
        BOOL GetSoften() { return GetFlag(STDMTL_SOFTEN); }
        BOOL GetFaceMap() { return GetFlag(STDMTL_FACEMAP); }
        BOOL GetTwoSided() { return GetFlag(STDMTL_2SIDE); }
        BOOL GetWire() { return GetFlag(STDMTL_WIRE); }
        BOOL GetWireUnits() { return GetFlag(STDMTL_WIRE_UNITS); }
        BOOL GetFalloffOut() { return GetFlag(STDMTL_FALLOFF_OUT); } 
        BOOL GetAmbDiffTexLock(){ return GetFlag(STDMTL_LOCK_ADTEX); } 
        int GetTransparencyType() {
            return (flags&STDMTL_FILT_TRANSP)?TRANSP_FILTER:
                flags&STDMTL_ADD_TRANSP ? 
                        TRANSP_ADDITIVE: TRANSP_SUBTRACTIVE;
            }
        Color GetFilter(TimeValue t);

        // these are stubs till i figure out scripting
        Color GetAmbient(TimeValue t);      
        Color GetDiffuse(TimeValue t);      
        Color GetSpecular(TimeValue t);
        float GetShininess( TimeValue t);       
        float GetShinStr(TimeValue t);  
        float GetSelfIllum(TimeValue t);
        BOOL  GetSelfIllumColorOn();
        Color GetSelfIllumColor(TimeValue t); 

        float GetOpacity( TimeValue t);     
        float GetOpacFalloff(TimeValue t);      
        float GetWireSize(TimeValue t);
        float GetIOR( TimeValue t);
        float GetDimIntens( TimeValue t);
        float GetDimMult( TimeValue t);
        float GetSoftenLevel( TimeValue t);
        BOOL MapEnabled(int i);
        float GetTexmapAmt(int imap, TimeValue t);

        // internal
        float GetOpacity() { return opacity; }      
        float GetOpacFalloff() { return opfall; }       
        float GetTexmapAmt(int imap);
        Color GetFilter();
        float GetIOR() { return ioRefract; }

        StdMtl2(BOOL loading = FALSE);
        BOOL ParamWndProc(HWND hwndDlg, UINT msg, WPARAM wParam, 
            LPARAM lParam);
        ParamDlg* CreateParamDlg(HWND hwMtlEdit, IMtlParams *imp);
        BOOL SetDlgThing(ParamDlg* dlg);
        void UpdateTexmaps();
        void UpdateMapButtons();
        void UpdateExtendedMapButtons();
        void UpdateMtlDisplay();
        void UpdateLockADTex( BOOL passOn );
        void UpdateExtraParams( ULONG stdParams );
        void UpdateSamplingParams();


        Color TranspColor(ShadeContext& sc, float opac, Color& diff);
        void Shade(ShadeContext& sc);
        float EvalDisplacement(ShadeContext& sc); 
        Interval DisplacementValidity(TimeValue t); 
        void Update(TimeValue t, Interval& validr);
        void Reset();
        void OldVerFix(int loadVer);
        void BumpFix();
        Interval Validity(TimeValue t);
        void NotifyChanged();

        // Requirements
        ULONG Requirements(int subMtlNum);
        void MappingsRequired(int subMtlNum, BitArray & mapreq, 
            BitArray &bumpreq);

        // Methods to access texture maps of material
        int NumSubTexmaps() { return STD2_NMAX_TEXMAPS; }
        Texmap* GetSubTexmap(int i) { return (*maps)[i].map; }
        int MapSlotType(int i);
        void SetSubTexmap(int i, Texmap *m);
        TSTR GetSubTexmapSlotName(int i);
        int SubTexmapOn(int i) { return  MAPACTIVE(i); } 
        long StdIDToChannel( long id ){ return stdIDToChannel[id]; }

        Class_ID ClassID();
        SClass_ID SuperClassID() { return MATERIAL_CLASS_ID; }
        void GetClassName(TSTR& s);

        void DeleteThis();

        int NumSubs() { return NUM_SUB_ANIMS; }  
        Animatable* SubAnim(int i);
        TSTR SubAnimName(int i);
        int SubNumToRefNum(int subNum);

        // JBW: add direct ParamBlock access
        int NumParamBlocks() { return 5; }
        IParamBlock2* GetParamBlock(int i);
        IParamBlock2* GetParamBlockByID(BlockID id);

        // From ref
        int NumRefs() { return NUM_REFS; }
        RefTargetHandle GetReference(int i);
        void SetReference(int i, RefTargetHandle rtarg);

        RefTargetHandle Clone(RemapDir &remap = NoRemap());
        RefResult NotifyRefChanged( Interval changeInt, 
            RefTargetHandle hTarget, 
           PartID& partID, RefMessage message );

        // IO
        IOResult Save(ISave *isave);
        IOResult Load(ILoad *iload);

    };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

#define NiStdMat StdMat2
#define NiParamBlock IParamBlock2
#define NiStdMtl StdMtl2

#define STDMTL_PB_OPAC      std2_opacity
#define STDMTL_PB_AMBIENT   shdr_ambient
#define STDMTL_PB_DIFFUSE   shdr_diffuse
#define STDMTL_PB_SELFI     shdr_self_illum_amnt
#define STDMTL_PB_SPECULAR  shdr_specular

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

#define MR3_CLASS_ID        Class_ID(0x17bb6854, 0xa5cba2a3)
#define MR3_NUM_CHANNELS    100
class MorphR3;

#define MorphExport __declspec( dllexport )

class morphChannel
{
public:

    // Construct/Destruct
    ~morphChannel();
    morphChannel();

    MorphR3     *mp;

    // Number of points and morphable points
    int         nPts;
    int         nmPts;

    // Actual morphable points
    Point3*     mPoints;
    Point3*     mDeltas;
    double*     mWeights;
    // Point indicies that are different from the host
    // mesh. This is a simple but efficient way to speed up the
    // morphing process.
    int*        mOptdata;
    // BitArray to check against for point selection
    BitArray    mSel;
    // INode that we use to update and reload from, if possible
    INode*      mConnection;
    // Name for the morph channel
    TSTR        mName;

    // Various, non-animatable stuff
    // mActive is TRUE if the channel has data in it in some form
    // mModded is TRUE if the channel has been changed in SOME form,
    //      ie, had its name changed or similar
    BOOL        mActive, mModded, mUseLimit, mUseSel;
    float       mSpinmin,mSpinmax;

    // TRUE if the channel has been marked as bad. It will not be 
    // considered when building the morph results.
    BOOL        mInvalid;

    // Channel enabled/disabled
    BOOL        mActiveOverride;

    // paramblock for the morph channels values
    IParamBlock* cblock;
    

    // Delete and reset channel
    MorphExport void ResetMe();


    MorphExport void AllocBuffers( int sizeA, int sizeB );

    // Do some rough calculations about how much space this channel
    // takes up
    // This isn't meant to be fast or terribly accurate!
    MorphExport float getMemSize();


    // The rebuildChannel call will recalculate the optimization data
    // and refill the mSel selection array. This will be called each time a
    // targeted node is changed, or any of the 'Update Target' buttons is
    // pressed on the UI
    MorphExport void rebuildChannel();

    // Initialize a channel using a scene node
    MorphExport void buildFromNode(INode *node , 
                                   BOOL resetTime=TRUE , 
                                   TimeValue t=0 );

    // Transfer data to another channel
    MorphExport morphChannel& operator=(morphChannel& from);

    // Load/Save channel to stream
    MorphExport IOResult Save(ISave* isave);
    MorphExport IOResult Load(ILoad* iload);
};

// Internally-used local object morph cache
class morphCache
{

public:

    BOOL CacheValid;

    Point3*     oPoints;
    double*     oWeights;
    BitArray    sel;

    int     Count;

    morphCache ();
    ~morphCache () { NukeCache(); }

    MorphExport void MakeCache(Object *obj);
    MorphExport void NukeCache();

    MorphExport BOOL AreWeCached();
};

#define PB_CL_AUTOLOAD      5

class MorphR3 : public Modifier, TimeChangeCallback {
    public:

        // Access to the interface
        static IObjParam *ip;
        
        // Pointer to the morph channels
        morphChannel        *chanBank;
        
        // Currently selected channel (0-9)
        int                 chanSel;
        
        // Currently viewable channel banks (0-99)
        int                 chanNum;

        // Spinners from main page
        ISpinnerControl     *chanSpins[10];

        // Spinners from global settings page
        ISpinnerControl     *glSpinmin,*glSpinmax;

        // Spinners from the channel params dlg
        ISpinnerControl     *cSpinmin,*cSpinmax;

        // Global parameter block
        IParamBlock         *pblock;

        // The window handles for the 4 rollout pages
        HWND hwGlobalParams, hwChannelList, hwChannelParams, 
                hwAdvanced, hwLegend;

        // For the namer dialog
        ICustEdit           *newname;

        // Morph Cache
        morphCache MC_Local;

        BOOL tccI;
        char trimD[50];

        // 'Save as Current' support
        BOOL recordModifications;
        int recordTarget;


        // Marker support
        Tab<int>            markerIndex;
        NameTab             markerName;
        int                 markerSel;


        // Channel operation flag for dialog use
        int                 cOp;
        int                 srcIdx;


        //Constructor/Destructor
        MorphR3();
        ~MorphR3();


        // TimeChangeCallback
        void TimeChanged(TimeValue t) {
            if(hwChannelList) Update_channelValues();

            Interval valid=FOREVER; int itmp; 
            Interface *Cip = GetCOREInterface();

            if(pblock&&Cip)
            {
                pblock->GetValue(PB_CL_AUTOLOAD, 0, itmp, valid);
                if(itmp==1) NotifyDependents(FOREVER, PART_OBJ, 
                                        REFMSG_CHANGE);
            }

        }


        // From Animatable
        void DeleteThis() { delete this; }
        void GetClassName(TSTR& s);
        virtual Class_ID ClassID() { return MR3_CLASS_ID;}      
        RefTargetHandle Clone(RemapDir& remap = NoRemap());
        TCHAR *GetObjectName();

        IOResult Load(ILoad *iload);
        IOResult Save(ISave *isave);

        //From Modifier
        ChannelMask ChannelsUsed()  
        { return PART_GEOM|PART_TOPO|SELECT_CHANNEL; }
        ChannelMask ChannelsChanged() { return PART_GEOM; }
        void ModifyObject(TimeValue t, ModContext &mc, 
            ObjectState *os, INode *node);
        Class_ID InputType() {
            // removed the following
            // it was screwing with modstack evaluation severely!
            //Interface *ip = GetCOREInterface();
            //if(ip&&ip->GetSelNodeCount()>1) return Class_ID(0,0);
            return defObjectClassID;
        }
        Interval LocalValidity(TimeValue t);
        void NotifyInputChanged(Interval changeInt, PartID partID, 
                    RefMessage message, ModContext *mc);

        // From BaseObject
        BOOL ChangeTopology() {return FALSE;}
        int GetParamBlockIndex(int id) {return id;}

        //From ReferenceMaker
        int NumRefs();
        RefTargetHandle GetReference(int i);
        void SetReference(int i, RefTargetHandle rtarg);
        
        int NumSubs();
        Animatable* SubAnim(int i);
        TSTR SubAnimName(int i);

        RefResult NotifyRefChanged( Interval changeInt,
            RefTargetHandle hTarget, 
           PartID& partID, RefMessage message);

        
        CreateMouseCallBack* GetCreateMouseCallBack() {return NULL;}
        void BeginEditParams(IObjParam *ip, ULONG flags,Animatable *prev);
        void EndEditParams(IObjParam *ip, ULONG flags,Animatable *next);

        Interval GetValidity(TimeValue t);
        ParamDimension *GetParameterDim(int pbIndex);
        TSTR GetParameterName(int pbIndex);

        // Handles the scroll bar on the channel list UI
        MorphExport void VScroll(int code, short int cpos );
        // Clamps channel number to valid range
        MorphExport void Clamp_chanNum();

        
        MorphExport void ChannelOp(int src, int targ, int flags);


        MorphExport void Update_globalParams();
        MorphExport void Update_advancedParams();   
        MorphExport void Update_channelParams();


        // evaluate the value increments setting
        MorphExport float GetIncrements();
        // SetScale on the channel list spinners
        MorphExport void Update_SpinnerIncrements();

        // Functions to update the channel list dialog box:
        MorphExport void Update_colorIndicators();
        MorphExport void Update_channelNames();
        MorphExport void Update_channelValues();
        MorphExport void Update_channelLimits();
        MorphExport void Update_channelInfo();
        MorphExport void Update_channelMarkers();
        // Seperated cause this function is pretty expensive
        // Lots done, complete update - calls all functions above
        MorphExport void Update_channelFULL();
        
        // Used to trim fp values to a number of decimal points
        MorphExport float TrimDown(float value, int decimalpts);



        BOOL inRender;

        int RenderBegin(TimeValue t, ULONG flags) { 
            inRender = TRUE;
            return 1;   
            }
        int RenderEnd(TimeValue t) {    
            inRender = FALSE;   
            return 1;   
            }
};

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

class NullView: public View {
    public:
        Point2 ViewToScreen(Point3 p) { return Point2(p.x,p.y); }
        NullView() 
        { 
            worldToView.IdentityMatrix(); 
            screenW=640.0f; 
            screenH = 480.0f; 
        }
    };

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

#define LOCAL_EULER_CONTROL_CLASS_ID        0x2018

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

#define VERTICAL_SUBANIM    0
#define HORIZONTAL_SUBANIM  1
#define ROTATION_SUBANIM    2

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#define I_SKIN 0x00010000

#define SKIN_INVALID_NODE_PTR 0
#define SKIN_OK               1

//#define SKIN_CLASSID Class_ID(0x68477bb4, 0x28cf6b86)
#define SKIN_CLASSID Class_ID(9815843,87654)

class ISkinContextData
{
public:
    virtual int GetNumPoints()=0;
    virtual int GetNumAssignedBones(int vertexIdx)=0;
    virtual int GetAssignedBone(int vertexIdx, int boneIdx)=0;
    virtual float GetBoneWeight(int vertexIdx, int boneIdx)=0;
    
    // These are only used for Spline animation
    virtual int GetSubCurveIndex(int vertexIdx, int boneIdx)=0;
    virtual int GetSubSegmentIndex(int vertexIdx, int boneIdx)=0;
    virtual float GetSubSegmentDistance(int vertexIdx, int boneIdx)=0;
    virtual Point3 GetTangent(int vertexIdx, int boneIdx)=0;
    virtual Point3 GetOPoint(int vertexIdx, int boneIdx)=0;

};

class ISkin 
{
public:
    virtual int GetBoneInitTM(INode *pNode, Matrix3 &InitTM, bool bObjOffset = false)=0;
    virtual int GetSkinInitTM(INode *pNode, Matrix3 &InitTM, bool bObjOffset = false)=0;
    virtual int GetNumBones()=0;
    virtual INode *GetBone(int idx)=0;
    virtual DWORD GetBoneProperty(int idx)=0;
    virtual ISkinContextData *GetContextInterface(INode *pNode)=0;

};
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

#endif