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


#include "Interact.h"

const char* Interact::ms_pcFilename = "bullet.nif";

//---------------------------------------------------------------------------
Interact::Interact()  :  m_fLastTime(-1.0f), m_spkTriShape(NULL),
    m_kLeftNormal(0.0f, 0.0f, 1.0f), m_kRightNormal(0.0f, 0.0f, -1.0f),
    m_kFrontNormal(1.0f, 0.0f, 0.0f), m_kBackNormal(-1.0f, 0.0f, 0.0f),
    m_kCeilingNormal(0.0f, -1.0f, 0.0f), m_kFloorNormal(0.0f, 1.0f, 0.0f),
    m_kGrateFrontNormal(-0.447214f, 0.894423f, 0.0f),
    m_kGrateBackNormal(-0.047619f, 0.476190f, -0.095238f)
{
    m_pkCollisionGroup = new NiCollisionGroup;
    assert(m_pkCollisionGroup);
}
//---------------------------------------------------------------------------
Interact::~Interact()
{
    // Walls and bullets are destroyed by CollideDemo::Terminate.  Do not
    // delete them here, just remove them from the containers.
    m_kWalls.RemoveAll();

    NiTMapIterator kPos = m_kBullets.GetFirstPos();
   
    while(kPos)
    {
        NiNode* pkNode;
        BulletRecord* pkRecord;
        m_kBullets.GetNext(kPos, pkNode, pkRecord);
        delete pkRecord;
    }

    m_kBullets.RemoveAll();

    delete m_pkCollisionGroup;
}
//---------------------------------------------------------------------------
void Interact::AddWall(NiNode* pkWall)
{
    m_kWalls.Add(pkWall);

    // Initialize wall for collision detection.
    // Note that AddCollidee() in this case will indirectly create collision
    // data, with CollisionMode set to USE_OBB.
    m_pkCollisionGroup->AddCollidee(pkWall);
}
//---------------------------------------------------------------------------
NiNode* Interact::MakeBullet(const char* acName)
{
    if (!m_spkTriShape)
    {
        // Load bullet tri-shape from file.
        NiStream kStream;
        if (!kStream.Load( NiApplication::ConvertMediaFilename(ms_pcFilename)))
        {
            NiMessageBox("Error loading file.","Error");
            return false;
        }

        int iCount = kStream.GetObjectCount();
        assert( iCount > 0 );
        
        // Find root of scene graph for bullet.
        NiNodePtr spkBulletRoot = NULL;
        for (int i = 0; i < iCount; i++)
        {
            NiObject* pkObject = kStream.GetObjectAt(i);

            if (NiIsKindOf(NiNode, pkObject))   // Set 1st node as root.
            {
                spkBulletRoot = (NiNode*)pkObject;
                break;
            }
        }

        m_spkTriShape =
            (NiTriShape*)(spkBulletRoot->GetObjectByName("bullet"));
    }

    NiTriShapePtr spkTriShape = (NiTriShape*)m_spkTriShape->Clone();

    assert(spkTriShape);

    NiNode* pkNode = new NiNode;
    pkNode->SetName(acName);
    pkNode->AttachChild(spkTriShape);
    pkNode->SetScale(0.015f);

    return pkNode;
}
//---------------------------------------------------------------------------
NiNode* Interact::ShootBullet(const char* acName, NiPoint3 &kLocPos,
    NiPoint3 &kLocVel, NiPoint3 &kLocAcc)
{
    // Create bullet and move it to proper location
    NiNode* pkBullet = MakeBullet(acName);
    pkBullet->SetTranslate(kLocPos.x, kLocPos.y, kLocPos.z);

    // Save for collision update
    BulletRecord* pkRecord = new BulletRecord;
    pkRecord->bCollided = false;
    pkRecord->fIntersectTime = NI_INFINITY;
    pkRecord->kLocAcc = kLocAcc;
    pkRecord->fMaxAngSpeed = 0.55f;
    pkRecord->fDissipate = 0.75f;
    pkRecord->kAngVel.MakeIdentity();
    pkRecord->iType = -1;
    m_kBullets.SetAt(pkBullet, pkRecord);

    // Initialize for collision detection.
    // Note that AddCollider() in this case will indirectly create collision
    // data, with CollisionMode set to USE_OBB.
    m_pkCollisionGroup->AddCollider(pkBullet);

    NiCollisionData* pkData = new NiCollisionData(pkBullet);

    // Note:  Default propagation mode is PROPAGATE_ALWAYS, and default
    // collision mode is NOTEST.  These are the settings we want for the
    // NiNode to which pkBullet is a pointer.

    assert(pkData);

    pkData->SetLocalVelocity(kLocVel); 
    pkData->SetCollideCallback(Callback);
    pkData->SetCollideCallbackData(this);

    pkBullet->Update(0.0f);
    
    return pkBullet;
}
//---------------------------------------------------------------------------
void Interact::UpdateCollisions(float fCurrentTime)
{
    if (m_fLastTime == -1.0f)   // Initial last time on the first pass.
    {
        m_fLastTime = fCurrentTime;
        return;
    }

    if (!m_kBullets.IsEmpty())
    {
        NiTMapIterator pvPos = m_kBullets.GetFirstPos();
        while (pvPos)
        {
            NiNode* pkBullet;
            BulletRecord* pkRecord;
            m_kBullets.GetNext(pvPos, pkBullet, pkRecord);
        }

        // As long as bullets exist, find collisions.

        float fDeltaTime = fCurrentTime - m_fLastTime;
        
        // Since all objects are OBB-based in this sample, collision detection
        // will always be OBB-vs.-OBB in this case.  If an OBB does not exist,
        // create one on the fly FindCollisions().
        m_pkCollisionGroup->FindCollisions(fDeltaTime);

        // Collision callbacks have provided bullet/wall info, update now.
        pvPos = m_kBullets.GetFirstPos();
        while (pvPos)
        {
            NiNode* pkBullet;
            BulletRecord* pkRecord;
            m_kBullets.GetNext(pvPos, pkBullet, pkRecord);
            if (pkRecord)
                UpdateBullet(fCurrentTime, fDeltaTime, pkBullet, *pkRecord);
        }
    }

    m_fLastTime = fCurrentTime;
}
//---------------------------------------------------------------------------
bool Interact::AdjustForPenetration(NiNode* pkBullet, NiPoint3& kPosition,
    const NiPoint3*& pkNormal)
{
    // If the penetration is negative, the bullet is penetrating through that
    // particular plane.  If the penetration is nonnegative, the bullet is on
    // or inside the room relative to that particular plane.
    //   left:         z = -1
    //   right:        z = 1
    //   front:        x = 0
    //   back:         x = 3
    //   ceiling:      y = 1
    //   floor:        y = 0, 0 <= x <= 2, -1 <= z <= 1
    //   grate front:  y = (x - 2)/2, x >= 2, z <= 1, 2*x - z <= 5
    //   grate back:   y = (x + 2*z)/10, x <= 3, z >= -1, 2*x - z >= 5

    m_fLeftPenetration = m_fRightPenetration = NI_INFINITY;
    m_fFrontPenetration = m_fBackPenetration = NI_INFINITY;
    m_fCeilingPenetration = m_fFloorPenetration = NI_INFINITY;
    m_fGrateFrontPenetration = m_fGrateBackPenetration = NI_INFINITY;

    NiTriShape* pkMesh = NiStaticCast(NiTriShape, pkBullet->GetAt(0));

    const unsigned int uiNumVertices = pkMesh->GetVertexCount();
    const NiPoint3* akModelVertices = pkMesh->GetVertices();
    for (unsigned int i = 0; i < uiNumVertices; i++)
    {
        NiPoint3 kVertex = pkMesh->GetWorldTranslate() +
            pkMesh->GetWorldScale() * (pkMesh->GetWorldRotate() *
            akModelVertices[i]);

        float fPenetration = kVertex.z + 1.0f;  // Left.
        if (fPenetration < m_fLeftPenetration)
            m_fLeftPenetration = fPenetration;

        fPenetration = 1.0f - kVertex.z;    // Right.
        if (fPenetration < m_fRightPenetration)
            m_fRightPenetration = fPenetration;

        fPenetration = kVertex.x;   // Front.
        if (fPenetration < m_fFrontPenetration)
            m_fFrontPenetration = fPenetration;

        fPenetration = 3.0f - kVertex.x;    // Back.
        if (fPenetration < m_fBackPenetration)
            m_fBackPenetration = fPenetration;

        fPenetration = 1.0f - kVertex.y;    // Ceiling.
        if (fPenetration < m_fCeilingPenetration)
            m_fCeilingPenetration = fPenetration;

        fPenetration = kVertex.y;   // Floor or grate.
        if (kVertex.x <= 2.0f)
        {
            // The vertex is vertically aligned with the floor.
            if (fPenetration < m_fFloorPenetration)
                m_fFloorPenetration = fPenetration;
        }
        else if (2.0f * kVertex.x - kVertex.z <= 5.0f)
        {
            // The vertex is vertically aligned with the grate front.
            fPenetration -= 0.5f * (kVertex.x - 2.0f);
            if (fPenetration < m_fGrateFrontPenetration)
                m_fGrateFrontPenetration = fPenetration;
        }
        else
        {
            // The vertex is vertically aligned with the grate back.
            fPenetration -= 0.1f * (kVertex.x + 2.0f * kVertex.z);
            if (fPenetration < m_fGrateBackPenetration)
                m_fGrateBackPenetration = fPenetration;
        }
    }

    if (m_fLeftPenetration < 0.0f)
    {
        kPosition.z -= m_fLeftPenetration;
        pkNormal = &m_kLeftNormal;
        return true;
    }

    if (m_fRightPenetration < 0.0f)
    {
        kPosition.z += m_fRightPenetration;
        pkNormal = &m_kRightNormal;
        return true;
    }

    if (m_fFrontPenetration < 0.0f)
    {
        kPosition.x -= m_fFrontPenetration;
        pkNormal = &m_kFrontNormal;
        return true;
    }

    if (m_fBackPenetration < 0.0f)
    {
        kPosition.x += m_fBackPenetration;
        pkNormal = &m_kBackNormal;
        return true;
    }

    if (m_fCeilingPenetration < 0.0f)
    {
        kPosition.y += m_fCeilingPenetration;
        pkNormal = &m_kCeilingNormal;
        return true;
    }

    if (m_fFloorPenetration < 0.0f)
    {
        kPosition.y -= m_fFloorPenetration;
        pkNormal = &m_kFloorNormal;
        return true;
    }

    if (m_fGrateFrontPenetration < 0.0f)
    {
        kPosition.y -= m_fGrateFrontPenetration;
        pkNormal = &m_kGrateFrontNormal;
        return true;
    }

    if (m_fGrateBackPenetration < 0.0f)
    {
        kPosition.y -= m_fGrateBackPenetration;
        pkNormal = &m_kGrateBackNormal;
        return true;
    }

    return false;
}
//---------------------------------------------------------------------------
void Interact::UpdateBullet(float fCurrentTime, float fDeltaTime,
    NiNode* pkBullet, BulletRecord &kRecord)
{
    // Get the old position and orientation.
    NiPoint3 kLocPos = pkBullet->GetTranslate();
    NiMatrix3 kLocOrient = pkBullet->GetRotate();
    const float fSpeedThreshold = 0.03f;
    float fSpeed = 0.0f;
    const NiPoint3* pkNormal;
    bool bAdjusted = false;

    // Get the old velocity.  If the bullet has stopped, there is no need to
    // process it further.
    NiCollisionData* pkData = NiGetCollisionData(pkBullet); 
    NiPoint3 kLocVel = pkData->GetLocalVelocity();

    if (kLocVel != NiPoint3::ZERO)
    {
        if (kRecord.bCollided)
        {
            // The bullet has collided with either another bullet or one of
            // the walls of the room.

            // Update the angular velocity.  This step approximates the "true
            // physics" by using a moment arm to determine how much the bullet
            // should rotate about its center of mass.  Compute the moment arm
            // from the bullet's location to the point of intersection.
            // Note:  This step assumes that the model and world coordinates
            // are the same.  For the more general case, the bullet's parent
            // node would need to be accessed to get its world inverse
            // transformation to convert from world space to model space.
            NiPoint3 kArm = kLocPos - kRecord.kIntersectPoint;

            // The angular speed is proportional to the linear speed and
            // inversely proportional to the moment arm length.  The physical
            // units are correct in the following sense.  For a particle
            // traveling on a circle of radius r, if dS is a small distance
            // traveled on the circle, then the angular change dA must satisfy
            // the relationship r*dA = ds.  Thus, dA/dt = (ds/dt)/r.  The
            // left-hand side is the angular speed and the right-hand side is
            // the magnitude of the linear velocity divided by the length of
            // a radial segment.
            float fAngSpeed = kLocVel.Length() / kArm.Length();
            if (fAngSpeed > kRecord.fMaxAngSpeed)
                fAngSpeed = kRecord.fMaxAngSpeed;

            NiPoint3 kAxis = kRecord.kWallNormal.UnitCross(kLocVel);
            if (kAxis != NiPoint3::ZERO)
            {
                kRecord.kAngVel.MakeRotation(fAngSpeed, kAxis.x, kAxis.y,
                    kAxis.z);
            }
            else
            {
                kRecord.kAngVel = NiMatrix3::IDENTITY;
            }
            kRecord.fMaxAngSpeed *= kRecord.fDissipate;
            kLocOrient = kLocOrient * kRecord.kAngVel;

            // Update the linear velocity by reflecting it through the
            // contact normal when that angle is obtuse.  If the angle is
            // acute, there is either grazing contact or slight penetration
            // of objects and one object is trying to move away from the
            // other.  In this case, the linear velocity is unadjusted.
            float fDot = 2.0f * (kRecord.kWallNormal.Dot(kLocVel));
            if ( fDot <= 0.0f )
                kLocVel -= kRecord.kWallNormal * fDot;

            // Update the position and velocity.
            kLocPos += (kLocVel + kRecord.kLocAcc * 0.5f * fDeltaTime) 
                * fDeltaTime;

            // Set the new position and orientation, and then update the
            // bullet.
            pkBullet->SetTranslate(kLocPos);
            pkBullet->SetRotate(kLocOrient);
            pkBullet->Update(fCurrentTime);

            // The new position and orientation might lead to penetration
            // with a non-bullet object.  Test for this circumstance and
            // adjust the bullet parameters, if necessary.
            bAdjusted = AdjustForPenetration(pkBullet, kLocPos, pkNormal);
            if (bAdjusted)
            {
                pkBullet->SetTranslate(kLocPos);
                pkBullet->Update(fCurrentTime);
            }

            // Dissipation of energy is implemented by reducing the speed of
            // the bullet.
            if (kRecord.iType == 0)
            {
                // Collision with another bullet.  Reduce the speed only if
                // the bullets are nearly on the ground; otherwise, you run
                // the risk of stopping the bullets in midair.
                if (m_fFloorPenetration <= 0.005f ||
                    m_fGrateFrontPenetration <= 0.005f ||
                    m_fGrateBackPenetration <= 0.005f)
                {
                    kLocVel *= kRecord.fDissipate;
                    fSpeed = kLocVel.Length();
                    
                    // For this particular sample app, objects that are
                    // motionless do not later re-enter the simulation as
                    // moveable objects.  Thus, we can regain performance by
                    // making motionless bullets collidees (moving bullets
                    // will bounce off of them, but they will no longer move).
                    if (fSpeed < fSpeedThreshold)
                    {
                        kLocVel = NiPoint3::ZERO;
                        m_pkCollisionGroup->RemoveCollider(pkBullet);
                        m_pkCollisionGroup->AddCollidee(pkBullet);
                    }
                }
            }
            else if (kRecord.iType == 1 || kRecord.iType == 2)
            {
                // Collision with the floor or grate.  Reduce the speed
                // always.
                kLocVel *= kRecord.fDissipate;
                fSpeed = kLocVel.Length();

                // For this particular sample app, objects that are motionless
                // do not later re-enter the simulation as moveable objects.  
                // Thus, we can regain performance by making motionless
                // bullets collidees (moving bullets will bounce off of them,
                // but they will no longer move).
                if (fSpeed < fSpeedThreshold)
                {
                    kLocVel = NiPoint3::ZERO;
                    m_pkCollisionGroup->RemoveCollider(pkBullet);
                    m_pkCollisionGroup->AddCollidee(pkBullet);
                }
            }
            // Else:  Collision with a wall or ceiling.
            // Don't reduce the speed in such cases to avoid bullets appearing
            // to be stuck in the wall or ceiling.
        }
        else
        {
            // The bullet is freely moving and has not collided with
            // anything else in the environment.  Move it according to
            // gravitational force.
            kLocPos += (kLocVel + kRecord.kLocAcc * 0.5f * fDeltaTime) 
                * fDeltaTime;
            kLocOrient = kLocOrient * kRecord.kAngVel;
            kLocVel += kRecord.kLocAcc * fDeltaTime;

            // Set the new position and orientation, and update the bullet.
            pkBullet->SetTranslate(kLocPos);
            pkBullet->SetRotate(kLocOrient);
            pkBullet->Update(fCurrentTime);

            // The new position and orientation might lead to penetration
            // with a non-bullet object.  Test for this circumstance and
            // adjust the bullet parameters, if necessary.
            bAdjusted = AdjustForPenetration(pkBullet, kLocPos, pkNormal);
            if (bAdjusted)
            {
                pkBullet->SetTranslate(kLocPos);
                pkBullet->Update(fCurrentTime);

                // Adjust the linear velocity.  The velocity is reflected as
                // if there had been a collision.
                kLocVel -= (*pkNormal) * (2.0f * (pkNormal->Dot(kLocVel)));
            }
        }

        pkData->SetLocalVelocity(kLocVel);  // Set the new linear velocity.
    }

    // Reset so that the collision callback can keep track of minimum time
    // of intersection.
    kRecord.fIntersectTime = NI_INFINITY;
    kRecord.bCollided = false;
    kRecord.iType = -1;
    m_kBullets.SetAt(pkBullet, &kRecord);
}
//---------------------------------------------------------------------------
int Interact::Callback(NiCollisionGroup::Intersect& kIntersect)
{
    // Determine which of the 2 colliding objects is the bullet (maybe both).
    NiNode* pkBullet;
    NiPoint3 kBulletNormal;
    NiPoint3 kWallNormal;

    // Collision Group guarantees that the first object in the kRecord is a
    // collider, so it's obviously a bullet.
    pkBullet = (NiNode*) kIntersect.pkRoot0;
    kBulletNormal = kIntersect.kNormal0;
    kWallNormal = kIntersect.kNormal1;

    NiCollisionData* pkData = NiGetCollisionData(pkBullet);

    Interact* pkThis = (Interact*) pkData->GetCollideCallbackData();
    
    BulletRecord* pkRecord;
    pkThis->m_kBullets.GetAt(pkBullet, pkRecord);

    assert(pkRecord);

    pkRecord->bCollided = true;

    // Keep track of the minimum time at which the bullet will collide
    // with another object.  We want the update routine to handle the
    // first object the bullet will hit.
    if (kIntersect.fTime < pkRecord->fIntersectTime)
    {
        pkRecord->fIntersectTime = kIntersect.fTime;
        pkRecord->kIntersectPoint = kIntersect.kPoint;
        pkRecord->kBulletNormal = kBulletNormal;
        pkRecord->kWallNormal = kWallNormal;

        const char* acName = kIntersect.pkRoot1->GetName();
        assert(acName);
        if (acName[0] == 'b')
            pkRecord->iType = 0;    // Bullet.
        else if (acName[0] == 'f')
            pkRecord->iType = 1;    // Floor.
        else if (acName[0] == 'g')
            pkRecord->iType = 2;    // Grate.
        else
            pkRecord->iType = 3;    // Wall.
    }

    pkThis->m_kBullets.SetAt(pkBullet, pkRecord);

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}
//---------------------------------------------------------------------------
