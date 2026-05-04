#include "Collision.h"
#include <assert.h>

namespace WhattaEngine
{
    bool Collision::DetectCrossTimes(float i_Object1Center, float i_Object1Extent, float i_Object2Center, float i_Object2Extent, 
        float i_travel, float& o_tEnter, float& o_tExit)
    {
        //assert(i_Object1Extent > 0.0f && i_Object2Extent > 0.0f);
        float start1 = i_Object1Center - i_Object1Extent;
        float end1 = i_Object1Center + i_Object1Extent;

        float start2 = i_Object2Center - i_Object2Extent;
        float end2 = i_Object2Center + i_Object2Extent;

        if (i_travel == 0)
        {
            if (end1 < start2 || start1 > end2)
            {
                return false;
            }
            else
            {
                o_tEnter = 0.0f;
                o_tExit = 1.0f;
                return true;
            }
        }
        o_tEnter = (start2 - end1) / i_travel;
        o_tExit = (end2 - start1) / i_travel;

        if (o_tEnter > o_tExit)
            std::swap(o_tEnter, o_tExit);
        
        return !(o_tEnter > 1.0f || o_tExit < 0.0f);
    }

    bool Collision::SweptAABBCollision(const GameObject& i_obj1, const GameObject& i_obj2, float i_dt, float& o_CollisionTime)
    {
        float enter = 0.0f;
        float exit = 1.0f;

        float entry_axis, exit_axis;
        Vector4 relativeVelocity = (i_obj2.GetVelocity() - i_obj1.GetVelocity()) * i_dt;
        
        Vector4 obj1WorldCenter = i_obj1.GetWorldMatrix() * i_obj1.m_BB.m_center;
        Vector4 obj2WorldCenter = i_obj2.GetWorldMatrix() * i_obj2.m_BB.m_center;

        Vector4 obj1BBWorldPos = i_obj1.GetPosition() + obj1WorldCenter;
        Vector4 obj2BBWorldPos = i_obj2.GetPosition() + obj2WorldCenter;

        if (!DetectCrossTimes(obj1BBWorldPos.GetXPosition(), i_obj1.m_BB.m_extents.GetXPosition(),
            obj2BBWorldPos.GetXPosition(), i_obj2.m_BB.m_extents.GetXPosition(), relativeVelocity.GetXPosition(),
            entry_axis, exit_axis))
            return false;
        
        enter = max(enter, entry_axis);
        exit = min(exit, exit_axis);

        if (!DetectCrossTimes(obj1BBWorldPos.GetYPosition(), i_obj1.m_BB.m_extents.GetYPosition(),
            obj2BBWorldPos.GetYPosition(), i_obj2.m_BB.m_extents.GetYPosition(), relativeVelocity.GetYPosition(),
            entry_axis, exit_axis))
            return false;

        enter = max(enter, entry_axis);
        exit = min(exit, exit_axis);

        if (enter > exit)
            return false;
        
        if (enter < 0.0f || enter > 1.0f)
            return false;

        o_CollisionTime = enter;
        return true;
    }
}