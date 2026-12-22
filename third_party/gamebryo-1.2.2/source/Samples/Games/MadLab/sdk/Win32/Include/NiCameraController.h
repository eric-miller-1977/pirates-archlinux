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

//---------------------------------------------------------------------------
//                  COMMENTARY
//---------------------------------------------------------------------------
/*

    This class is designed for implementing a simple camera controller. This 
camera controller makes a number of assumptions ( listed below) and it's 
basic functionality is sufficient for our demo needs. It is important to 
understand, in the design of this camera class we are balancing functionality 
and clarity. It is easily possible to create a much more feature rich 
controller but the overriding concerns in any demo are clarity, simplicity, 
and ease of use. For this reason only the barest minimum of access function 
has been provided and the assumptions have been hard coded.


    The design for controlling the user camera consists of two objects; the 
camera controller and the UI associated with it. The camera controller is 
the object that creates and maintains the scene graph structure necessary 
for controlling the camera as well as the camera manipulation it self. The 
camera controller reads it's command structure to determine how to manipulate 
the camera. The camera controller UI is responsible for interfacing between 
the user and the camera controller. The UI understands how the user input 
will be collected; keyboard, mouse, game pad. Further, the UI understands 
the effects of time it considers the camera translational and rotational 
velocities.


Assumptions:
-   Z axis is assumed to be the world up vector. (Typical out of 3DX Max)
-   The camera is looking down it's LOCAL X axis.
-   Left / Right  or Yaw rotation happens about the World Up Axis. 
-   Pitch happens about camera's Y axis.
-   The yaw rotation happens before the pitch ie. ZY (Not the standard order 
    of rotation, which is XYZ)
-   The Camera Controller has no concept of time.
-   Movement on the Z axis is along the World Z axis NOT the cameras Z axis.
-   Movement on the X axis is in the direction is in the direction the camera 
    is facing.
-   Movement on the Y axis moves the camera left and right.
-   The translational bounds are defined by an axis aligned bound box in the 
    local space of the controllers attaching point.
-   The only way to change camera controller values it by re-Initializing the 
    controller.
-   When using a Look At, control of Pitch and Yaw is disabled.
-   When using a Look At, if a look at node is provided it will be used in 
    preference to any look at translate provided.
-   When NOT using a Look At, a default rotation is applied to the camera. 
    This Roll changes the camera from the default Y up to Z up.
*/
//---------------------------------------------------------------------------

#ifndef NICAMERACONTROLLER_H
#define NICAMERACONTROLLER_H

#include <NiNode.h>
#include <NiPoint3.h>
class NiCamera;
class NiCameraCollisionManager;

class NiCameraController
{
public:

    // This command structure is used to control the camera controller.  
    // During update the controller will read it's internal command structure 
    // and act accordingly. An outside NiCameraControllerUI will be 
    // interpreting the users input and creating the proper commands.   
    class Command
    {
    public:
        bool m_bReset;
        NiPoint3 m_kDeltaTranslate;
        float m_fDeltaPitch;
        float m_fDeltaYaw;

        Command();
        void Clear();
    };

    class InitStruct
    {
    public:
        NiCamera* m_pkCamera;
        NiNode* m_pkAttachPoint;
        NiPoint3 m_kTranslate;
        float m_fPitch;
        float m_fYaw;

        bool m_bBoundTranslate;
        NiPoint3 m_kMinTranslate;
        NiPoint3 m_kMaxTranslate;

        bool m_bBoundYaw;
        float m_fMinYaw;
        float m_fMaxYaw;

        bool m_bBoundPitch;
        float m_fMinPitch;
        float m_fMaxPitch;
        
        bool m_bUseLookAt;
        NiPoint3 m_kLookAtTranslate;
        NiNode* m_pkLookAt;

        bool m_bUseCollision;
        
        InitStruct();
        void Clear();
    };

    NiCameraController();
    NiCameraController(InitStruct& kInitStruct);
    ~NiCameraController();

    void Initialize(InitStruct& kInitStruct);

    NiCameraController::Command& GetCommand();
    void SetCommand(NiCameraController::Command& kCommand);

    void Update(float fAccumTime);

    void MoveTo(const NiPoint3& kWorldPoint);
    void TurnTo(const NiPoint3& kWorldPoint);

    // Access functions
    NiPoint3& GetTranslate();
    float GetPitch();
    float GetYaw();
    NiCameraController::InitStruct& GetInitStruct();

    // Collision access
    void AddCollisionCollidee(NiAVObject* pkObj);
    void ResetCollisionCollidees();

    NiNode* GetTranslateNode();
    NiNode* GetRotateNode();
    NiNode* GetLookAtNode();
    NiNode* GetParentNode(void);
    void AttachToNode(NiNode* pkNode);

protected:

    InitStruct m_kInitStruct;   
    Command m_kCommand;

    NiNodePtr m_spTranslateNode;
    NiNodePtr m_spRotationNode;
    NiNodePtr m_spLookAtNode;
    NiNodePtr m_spParentNode;

    NiPoint3 m_kTranslate;
    float m_fYaw;
    float m_fPitch;

    void LimitToBounds();
    NiPoint3 CreateRotatedCameraVector(NiPoint3& kAxis);

    const static float ms_fCameraBoundRadius;
    NiCameraCollisionManager* m_pkCollisionMgr;
    NiPoint3 m_kLastWTrans;
};


#include "NiCameraController.inl"

#endif
