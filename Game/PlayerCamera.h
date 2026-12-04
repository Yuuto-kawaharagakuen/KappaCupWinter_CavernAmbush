#pragma once

class Player;

class PlayerCamera
{
public:
	~PlayerCamera();
	void Init();
	void Update(const Player& player);
	Vector3 ResolveCollision(const Vector3& target, const Vector3& desired) const;
	void AddShake(float trauma);
	float GetEyeHeight() const
	{
		return m_eyeHeight;
	}

private:
	void CalcThirdPerson(const Player& player, Vector3& position, Vector3& target, float& shake) const;
	void CalcFirstPerson(const Player& player, Vector3& position, Vector3& target, float& shake);
	void ApplyShake(const Player& player, float shake, Vector3& position, Vector3& target);
	float ApplyTrauma(const Player& player, Vector3& position, Vector3& target);
	float GetDeathRate() const;

	SphereCollider m_collider;
	float m_baseViewAngle = 0.0f;
	float m_shakeTime = 0.0f;
	float m_eyeHeight = 0.0f;
	float m_deathTimer = 0.0f;
	float m_trauma = 0.0f;
	float m_traumaTime = 0.0f;
};
