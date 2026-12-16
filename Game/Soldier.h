#pragma once
#include "EnemyBase.h"

class Player;

class Soldier : public EnemyBase
{
public:
	enum EnState
	{
		enState_Patrol,
		enState_Alert,
		enState_Attack,
	};
	enum EnType
	{
		enType_Normal,
		enType_Shield,
		enType_Captain,
	};
	enum EnPersonality
	{
		enPersonality_Rifleman,
		enPersonality_Cautious,
		enPersonality_Rusher,
		enPersonality_Ambusher,
	};

	Soldier();
	~Soldier();

	void SetYaw(float yaw)
	{
		m_yaw = yaw;
	}
	void SetType(EnType type)
	{
		m_type = type;
	}
	EnType GetType() const
	{
		return m_type;
	}
	void SetPersonality(EnPersonality personality)
	{
		m_personality = personality;
	}
	void AddPatrolPoint(const Vector3& point)
	{
		m_patrolPoints.push_back(point);
	}
	EnState GetState() const
	{
		return m_state;
	}

protected:
	void OnStart() override;
	void UpdateAlive() override;
	void OnDamage() override;
	void OnDead() override;
	bool HitTestGuard(const Vector3& start, const Vector3& end, float radius, float& hitRate) const override;
	void OnGuardHit() override;
	void Render(RenderContext& rc) override;

private:
	enum EnCoverPhase
	{
		enCoverPhase_None,
		enCoverPhase_Move,
		enCoverPhase_Hide,
		enCoverPhase_LeanOut,
		enCoverPhase_LeanShoot,
		enCoverPhase_LeanBack,
	};
	enum EnRocketState
	{
		enRocketState_Ready,
		enRocketState_Aiming,
		enRocketState_Reloading,
	};
	enum EnAnimationClip
	{
		enAnimationClip_Idle,
		enAnimationClip_Walk,
		enAnimationClip_Shoot,
		enAnimationClip_Death,
		enAnimationClip_Look,
		enAnimationClip_Aim,
		enAnimationClip_AimWalk,
		enAnimationClip_Run,
		enAnimationClip_Back,
		enAnimationClip_StrafeL,
		enAnimationClip_StrafeR,
		enAnimationClip_Hit,
		enAnimationClip_AimIdle,
		enAnimationClip_CrouchAim,
		enAnimationClip_Num,
	};

	void UpdateStuck(float deltaTime);
	void UpdateAvoid(float deltaTime);
	void GiveUpMove();
	void AdvancePatrolPoint();
	void UpdatePatrol(float deltaTime);
	void UpdateAlert(float deltaTime);
	void UpdateAttack(float deltaTime);
	void UpdateAttackStrafe(float deltaTime, bool isTracking);
	void UpdateCoverAttack(float deltaTime, bool isTracking);
	void UpdateRushAttack(float deltaTime, bool isTracking);
	void UpdateAmbushAttack(float deltaTime, bool isTracking);
	void UpdateDiveShoot(float deltaTime);
	float GetLostTime() const;
	float GetReactionTime() const;
	bool IsPlayerVulnerable() const;
	void UpdateRocket(float deltaTime);
	void StartRocketAim();
	void FireRocket();
	void HideLoadedRocket();
	void UpdateAimGlow(float glow, float rate);
	bool FindCover();
	bool FindFloor(const Vector3& position, Vector3& floorPosition) const;
	bool StepTo(const Vector3& target, float speed);
	void UpdateLean(float deltaTime);
	void InitLeanBones(Bone* bone);
	void ApplyUpperLean();
	void InitShield();
	void UpdateShield();
	bool ChooseAttackMove();
	bool IsReachable(const Vector3& target, Vector3& floorPosition) const;
	void ChangeState(EnState state);
	bool CanSeePlayer() ;
	bool CanSensePlayer() const;
	bool IsSightBlocked(const Vector3& start, const Vector3& end) const;
	bool MoveTo(const Vector3& target, float speed);
	void TurnTo(const Vector3& target, float deltaTime);
	void TurnToYaw(float targetYaw, float deltaTime);
	void ApproachLookingAround(const Vector3& target, float deltaTime);
	void Shoot();
	void UpdateMark(float deltaTime);
	void UpdatePaused() override;
	void UpdateAnimation();
	void UpdateHitHeight(float deltaTime);
	void UpdateFootstep(bool isWalking, float animationSpeed, float stepInterval);
	EnAnimationClip ChooseMoveClip(float speed, float& animationSpeed, float& stepInterval) const;
	Vector3 GetEyePosition() const;
	Vector3 GetPlayerAimPosition() const;
	Vector3 GetBonePosition(int boneId) const;
	void UpdateBurst(float deltaTime, bool canFire);
	void AlertNeighbors();
	void ReceiveAlert(const Vector3& position);
	void UpdatePendingAlert(float deltaTime);
	void StopBurst(float delay);

	Player* m_player = nullptr;
	AnimationClip m_animationClips[enAnimationClip_Num];
	EnAnimationClip m_currentAnimation = enAnimationClip_Num;
	bool m_isShooting = false;
	EnState m_state = enState_Patrol;
	std::vector<Vector3> m_patrolPoints;
	int m_patrolIndex = 0;
	float m_waitTimer = 0.0f;
	float m_yaw = 0.0f;
	Vector3 m_lastKnownPosition = Vector3::Zero;
	float m_lostTimer = 0.0f;
	float m_alertTimer = 0.0f;
	float m_suspicion = 0.0f;
	Vector3 m_prevPosition = Vector3::Zero;
	Vector3 m_avoidDirection = Vector3::Zero;
	float m_lastMoveIntent = 0.0f;
	float m_stuckTimer = 0.0f;
	float m_freeTimer = 0.0f;
	float m_avoidTimer = 0.0f;
	int m_avoidCount = 0;
	float m_lookPhase = 0.0f;
	float m_shotTimer = 0.0f;
	float m_reactionTimer = 0.0f;
	bool m_isAttackMoving = false;
	float m_attackTimer = 0.0f;
	Vector3 m_attackMoveTarget = Vector3::Zero;
	float m_strafeSide = 1.0f;
	float m_stepTimer = 0.0f;
	float m_jitter = 1.0f;
	float m_reactionTime = 0.45f;
	int m_burstLeft = 0;
	bool m_missBurst = false;
	bool m_isSteady = false;
	EnPersonality m_personality = enPersonality_Rifleman;
	bool m_isCrouching = false;
	float m_diveShootTimer = 0.0f;
	float m_rushCheckTimer = 0.0f;
	bool m_canRush = true;
	float m_rushStop = 300.0f;
	float m_staggerTimer = 0.0f;
	float m_staggerImmuneTimer = 0.0f;
	float m_flinch = 0.0f;
	bool m_wasPlayerUnderground = false;
	float m_lookTimer = 0.0f;
	float m_lookYaw = 0.0f;
	float m_pendingAlertTimer = -1.0f;
	Vector3 m_pendingAlertPosition = Vector3::Zero;

	FontRender m_mark;
	float m_markTimer = 0.0f;
	bool m_isMarkVisible = false;

	EnType m_type = enType_Normal;
	ModelRender m_shield;
	int m_shieldMountBoneId = -1;
	int m_muzzleBoneId = -1;
	bool m_isShieldHit = false;
	bool m_hasEngaged = false;
	Vector3 m_shieldPosition = Vector3::Zero;
	EnCoverPhase m_coverPhase = enCoverPhase_None;
	Vector3 m_coverPosition = Vector3::Zero;
	Vector3 m_peekPosition = Vector3::Zero;
	float m_coverTimer = 0.0f;
	float m_coverSearchTimer = 0.0f;
	int m_leanShots = 0;
	float m_leanSide = 1.0f;
	float m_lean = 0.0f;
	int m_leanPivotBoneId = -1;
	std::vector<Bone*> m_leanBones;
	EnRocketState m_rocketState = enRocketState_Ready;
	float m_rocketTimer = 0.0f;
	int m_rocketBoneId = -1;
	std::unique_ptr<PointLight> m_aimLight;
	ForwardModel m_aimGlow;
	Vector4 m_aimGlowColor = Vector4::White;
	float m_aimBlinkPhase = 0.0f;
	bool m_isAimGlowVisible = false;
};
