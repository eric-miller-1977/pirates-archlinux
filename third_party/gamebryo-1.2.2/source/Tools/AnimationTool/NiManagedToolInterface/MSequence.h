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

#pragma once

#include "MTransition.h"

namespace NiManagedToolInterface
{
    public __gc class MAnimation;
    public __gc class MSequence : public System::IComparable
    {
    public:
        int CompareTo(Object* pkObject);

        static const float INVALID_TIME = -NI_INFINITY;

		__gc class MTextKey
        {
        public:
			MTextKey(NiTextKey* pkKey);
			__property float get_Time();
            __property String* get_Text();
            
		protected:
			float m_fTime;
			String* m_strText;
		};

        __gc class MInvalidSequenceInfo
        {
        public:
            unsigned int SequenceID;
            String* Name;
            String* Filename;
            String* OriginalFilename;
            int AnimIndex;
        };

        __gc class MInterpolatorInfo
        {
        public:
            __value enum KeyContent: unsigned char
            {
                FLOATKEY = NiAnimationKey::FLOATKEY,
                POSKEY = NiAnimationKey::POSKEY,
                ROTKEY = NiAnimationKey::ROTKEY,
                COLORKEY = NiAnimationKey::COLORKEY,
                TEXTKEY = NiAnimationKey::TEXTKEY,
                BOOLKEY = NiAnimationKey::BOOLKEY,
                NUMKEYCONTENTS  = NiAnimationKey::NUMKEYCONTENTS
            };

            __value enum KeyType : unsigned char
            {
                NOINTERP  = NiAnimationKey::NOINTERP,
                LINKEY  = NiAnimationKey::LINKEY,
                BEZKEY  = NiAnimationKey::BEZKEY,
                TCBKEY  = NiAnimationKey::TCBKEY,
                EULERKEY  = NiAnimationKey::EULERKEY,
                STEPKEY = NiAnimationKey::STEPKEY,
                NUMKEYTYPES = NiAnimationKey::NUMKEYTYPES
            };
            MInterpolatorInfo(NiInterpolator* pkInterp,
                NiControllerSequence::IDTag* pkTag);
            // Properties.
            __property String* get_RTTI();
            __property String* get_AVObjectName();
            __property String* get_PropertyType();
            __property String* get_ControllerType();
            __property String* get_ControllerID();
            __property String* get_InterpolatorID();
            
            unsigned short GetKeyChannelCount();
            unsigned int GetKeyCount(unsigned short usChannel);
            KeyType GetKeyType(unsigned short usChannel);
            KeyContent GetKeyContent(unsigned short usChannel);
            bool GetChannelPosed(unsigned short usChannel);
            unsigned int GetAllocatedSize(unsigned short usChannel);
            bool IsBSplineInterpolator();
            unsigned int GetDimension(unsigned short usChannel);
            unsigned int GetDegree(unsigned short usChannel);
			
        protected:
            NiInterpolator* m_pkInterpolator;
            NiControllerSequence::IDTag* m_pkIDTag;
        };

        // Events.
        __value enum PropertyType : unsigned char
        {
            Prop_SequenceID,
            Prop_Name,
            Prop_Filename,
            Prop_AnimIndex,
			Prop_Activated
        };

		__value enum AnimState: unsigned char
		{
			INACTIVE = NiControllerSequence::INACTIVE,
			ANIMATING  = NiControllerSequence::ANIMATING,
            EASEIN = NiControllerSequence::EASEIN,
            EASEOUT = NiControllerSequence::EASEOUT,
            TRANSSOURCE = NiControllerSequence::TRANSSOURCE,
            TRANSDEST = NiControllerSequence::TRANSDEST,
			MORPHSOURCE  = NiControllerSequence::MORPHSOURCE
		};
        
        // Properties.
        __property unsigned int get_SequenceID();
        __property void set_SequenceID(unsigned int uiSequenceID);
        __property String* get_Name();
        __property void set_Name(String* strName);
        __property String* get_Filename();
        __property void set_Filename(String* strFilename);
        __property int get_AnimIndex();
        __property void set_AnimIndex(int iAnimIndex);
        __property bool get_Loop();
        __property float get_Frequency();
        __property float get_Phase();
        __property float get_BeginKeyTime();
        __property float get_EndKeyTime();
        __property float get_Length();
        __property float get_LastTime();
        __property float get_LastScaledTime();
        __property MTransition* get_Transitions()[];
        __property MInterpolatorInfo* get_InterpolatorInfo()[];
		__property MTextKey* get_TextKeys()[];

        __property float get_AdjustedBeginKeyTime();
        __property float get_AdjustedEndKeyTime();

        __property float get_DefaultPositionTime();
        __property void set_DefaultPositionTime(float fTime);

#ifdef NDL_DEBUG
        __property void set_Frequency(float fFrequency);
        __property void set_Phase(float fPhase);
#endif
		AnimState GetAnimState();

        MSequence(MAnimation* pkAnimation, 
            NiKFMTool::Sequence* pkSequence,
            NiControllerSequence* pkControllerSequence);
        void DeleteContents();

        void RebuildTransitionsArray();
        MTransition* GetTransition(unsigned int uiDesID);

        float GetKeyTimeAt(String* strKeyText);
        float GetAdjustedKeyTimeAt(String* strKeyText);
        float AdjustTime(float fTime);
        float InvAdjustTime(float fTime);


        // To support animation accumulation caching.
        void StoreAccum();
        void RestoreAccum();

        bool IsDeleted();
        virtual String* ToString();

        bool CanSyncTo(MSequence* pkSequence);
        float FindCorrespondingMorphFrame(MSequence* pkPartnerSequence,
            float fFrameTime);

        NiControllerSequence* GetControllerSequence();

    protected:
        NiKFMTool::Sequence* m_pkSequence;
        NiControllerSequence* m_pkControllerSequence;

        MTransition* m_aTransitions[];

        NiQuatTransform* m_pkStoredAccum;
        MAnimation* m_pkAnimation;
        bool m_bDisposed;

        void FillArrays();
		void ClearArrays();
        MInterpolatorInfo* m_aInterpolatorInfo[];
		MTextKey* m_aTextKeys[];

        float m_fDefaultPositionTime;
    };
}
