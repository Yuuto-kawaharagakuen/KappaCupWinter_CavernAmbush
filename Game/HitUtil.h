#pragma once
#include "MathUtil.h"

namespace HitUtil
{
	struct StaticSweepResult : public btCollisionWorld::ConvexResultCallback
	{
		bool isHit = false;
		float hitFraction = 1.0f;
		btScalar addSingleResult(btCollisionWorld::LocalConvexResult& convexResult, bool normalInWorldSpace) override
		{
			const btCollisionObject* object = convexResult.m_hitCollisionObject;
			if (object->getUserIndex() == enCollisionAttr_Character
				|| object->getInternalType() == btCollisionObject::CO_GHOST_OBJECT) {
				return 1.0f;
			}
			if (convexResult.m_hitFraction < hitFraction) {
				hitFraction = convexResult.m_hitFraction;
				isHit = true;
			}
			return convexResult.m_hitFraction;
		}
	};

	struct StaticRayResult : public btCollisionWorld::RayResultCallback
	{
		btScalar addSingleResult(btCollisionWorld::LocalRayResult& rayResult, bool normalInWorldSpace) override
		{
			const btCollisionObject* object = rayResult.m_collisionObject;
			if (object->getUserIndex() == enCollisionAttr_Character
				|| object->getInternalType() == btCollisionObject::CO_GHOST_OBJECT) {
				return m_closestHitFraction;
			}
			m_closestHitFraction = rayResult.m_hitFraction;
			m_collisionObject = object;
			return rayResult.m_hitFraction;
		}
	};

	inline bool StaticRayTest(const Vector3& start, const Vector3& end, Vector3& hitPos)
	{
		StaticRayResult result;
		btVector3 from(start.x, start.y, start.z);
		btVector3 to(end.x, end.y, end.z);
		PhysicsWorld::GetInstance()->GetDynamicWorld()->rayTest(from, to, result);
		if (!result.hasHit()) {
			return false;
		}
		hitPos.Lerp(result.m_closestHitFraction, start, end);
		return true;
	}

	inline float ClosestSegmentSegment(
		const Vector3& p1, const Vector3& q1,
		const Vector3& p2, const Vector3& q2,
		float& s, float& t)
	{
		const float epsilon = 0.0001f;
		Vector3 d1 = q1 - p1;
		Vector3 d2 = q2 - p2;
		Vector3 r = p1 - p2;
		float a = d1.Dot(d1);
		float e = d2.Dot(d2);
		float f = d2.Dot(r);

		if (a <= epsilon && e <= epsilon) {
			s = t = 0.0f;
			return r.Length();
		}
		if (a <= epsilon) {
			s = 0.0f;
			t = MathUtil::Clamp01(f / e);
		}
		else {
			float c = d1.Dot(r);
			if (e <= epsilon) {
				t = 0.0f;
				s = MathUtil::Clamp01(-c / a);
			}
			else {
				float b = d1.Dot(d2);
				float denom = a * e - b * b;
				s = denom > epsilon ? MathUtil::Clamp01((b * f - c * e) / denom) : 0.0f;
				t = (b * s + f) / e;
				if (t < 0.0f) {
					t = 0.0f;
					s = MathUtil::Clamp01(-c / a);
				}
				else if (t > 1.0f) {
					t = 1.0f;
					s = MathUtil::Clamp01((b - c) / a);
				}
			}
		}

		Vector3 diff = (p1 + d1 * s) - (p2 + d2 * t);
		return diff.Length();
	}

	inline bool SegmentBox(
		const Vector3& start, const Vector3& end,
		const Vector3& center, const Vector3& axisX, const Vector3& axisY, const Vector3& axisZ,
		const Vector3& halfExtents, float& hitRate)
	{
		Vector3 relative = start - center;
		Vector3 delta = end - start;
		float starts[3] = { relative.Dot(axisX), relative.Dot(axisY), relative.Dot(axisZ) };
		float deltas[3] = { delta.Dot(axisX), delta.Dot(axisY), delta.Dot(axisZ) };
		float extents[3] = { halfExtents.x, halfExtents.y, halfExtents.z };
		float enter = 0.0f;
		float exit = 1.0f;
		for (int i = 0; i < 3; i++) {
			if (fabsf(deltas[i]) < 0.0001f) {
				if (starts[i] < -extents[i] || starts[i] > extents[i]) {
					return false;
				}
				continue;
			}
			float t0 = (-extents[i] - starts[i]) / deltas[i];
			float t1 = (extents[i] - starts[i]) / deltas[i];
			if (t0 > t1) {
				std::swap(t0, t1);
			}
			enter = max(enter, t0);
			exit = min(exit, t1);
			if (enter > exit) {
				return false;
			}
		}
		hitRate = enter;
		return true;
	}

	inline bool SegmentCapsule(
		const Vector3& start, const Vector3& end, float radius,
		const Vector3& footPosition, float capsuleRadius, float capsuleHeight,
		float& hitRate)
	{
		Vector3 bottom = footPosition;
		bottom.y += capsuleRadius;
		Vector3 top = bottom;
		top.y += capsuleHeight;

		float s = 0.0f;
		float t = 0.0f;
		float distance = ClosestSegmentSegment(start, end, bottom, top, s, t);
		if (distance > capsuleRadius + radius) {
			return false;
		}
		hitRate = s;
		return true;
	}
}
