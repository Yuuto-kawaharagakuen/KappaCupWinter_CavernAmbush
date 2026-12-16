#pragma once

class Player;

class EnemyBase : public IGameObject
{
public:
	EnemyBase();
	virtual ~EnemyBase();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;

	void SetPosition(const Vector3& position)
	{
		m_position = position;
	}
	const Vector3& GetPosition() const
	{
		return m_position;
	}
	bool IsDead() const
	{
		return m_hp <= 0;
	}
	int GetHp() const
	{
		return m_hp;
	}
	int GetMaxHp() const
	{
		return m_maxHp;
	}
	bool HitTest(const Vector3& start, const Vector3& end, float radius, float& hitRate, bool* isGuarded = nullptr) const;
	bool Damage(int amount, const Vector3& direction);
	void GuardHit()
	{
		OnGuardHit();
	}

protected:
	void InitBase(const char* modelPath, int maxHp, float radius, float height, AnimationClip* animationClips = nullptr, int numAnimationClips = 0);
	virtual void OnStart() {}
	virtual void UpdateAlive() {}
	virtual bool CanTakeDamage(const Vector3& direction) const
	{
		return true;
	}
	virtual bool HitTestGuard(const Vector3& start, const Vector3& end, float radius, float& hitRate) const
	{
		return false;
	}
	virtual void OnGuardHit() {}
	virtual void OnDamage() {}
	virtual void OnDead() {}
	virtual bool UseGravity() const
	{
		return true;
	}
	virtual void UpdateDeath();
	virtual void UpdatePaused() {}
	void SetHitHeight(float height)
	{
		m_hitHeight = height;
	}
	float GetHitHeight() const
	{
		return m_hitHeight;
	}
	Vector3 GetForward() const;
	float GetSwitchDarkness() const;

	CharacterController m_charaCon;
	ModelRender m_model;
	Vector3 m_position = Vector3::Zero;
	Quaternion m_rotation = Quaternion::Identity;
	Vector3 m_moveSpeed = Vector3::Zero;
	float m_deathAnimationTime = 0.0f;
	float m_modelScale = 1.0f;

private:
	void UpdateModel();

	Player* m_worldPlayer = nullptr;
	int m_hp = 1;
	int m_maxHp = 1;
	float m_radius = 0.0f;
	float m_hitHeight = 0.0f;
	float m_damageFlashTimer = 0.0f;
	float m_deathTimer = 0.0f;
	bool m_isInitialized = false;
};
