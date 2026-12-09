#pragma once
#include "EnemyBase.h"

class Player;

class Boss : public EnemyBase
{
public:
	Boss();
	~Boss();

	void SetYaw(float yaw)
	{
		m_yaw = yaw;
	}
	bool IsDefeated() const
	{
		return m_isDefeated;
	}
	bool IsBattle() const
	{
		return m_isBattle;
	}
	bool IsBreakdown() const
	{
		return m_phase == enPhase_Breakdown;
	}
	float GetBreakdownTime() const
	{
		return m_breakdownTimer;
	}
	bool ConsumeLandFlag()
	{
		bool isLanded = m_isLandedFlag;
		m_isLandedFlag = false;
		return isLanded;
	}
	bool ConsumeJetBlastFlag()
	{
		bool isBlast = m_isJetBlastFlag;
		m_isJetBlastFlag = false;
		return isBlast;
	}

protected:
	void OnStart() override;
	void UpdateAlive() override;
	void OnDamage() override;
	void OnDead() override;
	bool CanTakeDamage(const Vector3& direction) const override;
	bool UseGravity() const override
	{
		return m_phase == enPhase_Ground;
	}
	void UpdateDeath() override;
	void Render(RenderContext& rc) override;

private:
	enum EnAnimationClip
	{
		enAnimationClip_Idle,
		enAnimationClip_Shoot,
		enAnimationClip_Throw,
		enAnimationClip_Death,
		enAnimationClip_Hit,
		enAnimationClip_Walk,
		enAnimationClip_StrafeL,
		enAnimationClip_StrafeR,
		enAnimationClip_Back,
		enAnimationClip_Num,
	};
	enum EnPhase
	{
		enPhase_Air,
		enPhase_Breakdown,
		enPhase_Ground,
	};
	enum EnCoverPhase
	{
		enCoverPhase_None,
		enCoverPhase_Move,
		enCoverPhase_Hide,
		enCoverPhase_PeekOut,
		enCoverPhase_PeekShoot,
		enCoverPhase_PeekBack,
	};
	enum EnAttack
	{
		enAttack_Rest,
		enAttack_Rifle,
		enAttack_Grenade,
	};

	void InitJets();
	void UpdateWait();
	void UpdateHover(float deltaTime);
	void UpdateMove(float deltaTime);
	void StartBreakdown();
	void UpdateBreakdown(float deltaTime);
	void UpdateGroundMove(float deltaTime);
	bool UpdateGroundCover(float deltaTime, Vector3& desired);
	bool FindGroundCover();
	bool IsHiddenFromPlayer(const Vector3& floor) const;
	bool IsGroundPathClear(const Vector3& from, const Vector3& to, Vector3* floorOut) const;
	float ProbeFloorY(const Vector3& point, float baseY, bool& isFound) const;
	bool IsFloorAheadBlocked(const Vector3& direction) const;
	bool CanStartAttack() const;
	Vector3 MoveToward(const Vector3& target, float speed, bool& isArrived) const;
	void UpdateJetSmoke(float deltaTime);
	EnAnimationClip ChooseMoveClip() const;
	Vector3 GetJetCenter() const;
	bool ChooseMoveTarget();
	void UpdateAttack(float deltaTime);
	void StartRest(float time);
	bool ShouldThrowGrenade() const;
	float GetHorizontalDistanceToPlayer() const;
	void ShootRifle();
	void StartThrow();
	void ReleaseGrenade();
	void TurnToPlayer(float deltaTime);
	void PlayClip(EnAnimationClip clip, float speed, float blendTime);
	void UpdateAnimation();
	void UpdateJets(float deltaTime);
	void UpdateJetSound();
	void StopJets();
	bool CanSeePlayer() const;
	bool IsSightBlocked(const Vector3& start, const Vector3& end) const;
	float FindFloorY(const Vector3& position, bool& isFound) const;
	float FindCeilingY(const Vector3& position, bool& isFound) const;
	Vector3 GetBonePosition(int boneId, const Vector3& fallbackOffset) const;
	Vector3 GetPlayerAimPosition() const;

	struct Jet
	{
		ForwardModel flame;
		int boneId = -1;
		Vector3 fallbackOffset = Vector3::Zero;
	};

	Player* m_player = nullptr;
	AnimationClip m_animationClips[enAnimationClip_Num];
	EnAnimationClip m_currentAnimation = enAnimationClip_Num;
	bool m_isAnimationLocked = false;
	bool m_isBattle = false;
	bool m_isDefeated = false;
	float m_yaw = 0.0f;
	float m_hoverPhase = 0.0f;
	Vector3 m_horizontalSpeed = Vector3::Zero;
	Vector3 m_moveTarget = Vector3::Zero;
	bool m_hasMoveTarget = false;
	float m_moveTimer = 0.0f;
	EnAttack m_attack = enAttack_Rest;
	float m_attackTimer = 0.0f;
	int m_shotsLeft = 0;
	float m_grenadeCooldown = 0.0f;
	bool m_isGrenadeReleased = false;
	float m_hitCooldown = 0.0f;
	int m_muzzleBoneId = -1;
	int m_rightHandBoneId = -1;
	Jet m_jets[2];
	bool m_isJetOn = true;
	std::unique_ptr<PointLight> m_jetLight;
	float m_jetEmission = 1.0f;
	float m_jetFlicker = 0.0f;
	SoundSource* m_jetSound = nullptr;
	EnPhase m_phase = enPhase_Air;
	float m_breakdownTimer = 0.0f;
	float m_landTimer = -1.0f;
	float m_tilt = 0.0f;
	float m_tiltDirection = 1.0f;
	float m_sputterTimer = 0.0f;
	float m_smokeTimer = 0.0f;
	bool m_isJetSputterOn = true;
	bool m_isLandedFlag = false;
	bool m_isJetBlastFlag = false;
	EnCoverPhase m_coverPhase = enCoverPhase_None;
	Vector3 m_coverPosition = Vector3::Zero;
	Vector3 m_peekPosition = Vector3::Zero;
	float m_coverTimer = 0.0f;
	float m_coverSearchTimer = 0.0f;
	int m_coverCycles = 0;
	float m_deathTimer = 0.0f;
	float m_deathSpeedY = 0.0f;
	float m_deathFloorY = 0.0f;
};
