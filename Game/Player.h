#pragma once

#include "SandSplash.h"
#include "PlayerCamera.h"

class Player : public IGameObject
{
public:
	enum EnState
	{
		enState_Surface,
		enState_Dive,
	};

	static constexpr float EYE_HEIGHT = 160.0f;
	static constexpr float SWITCH_CUT = 0.5f;
	static constexpr float LEAN_ROLL = 15.0f;

	Player();
	~Player();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;

	const Vector3& GetPosition() const
	{
		return m_position;
	}
	void SetPosition(const Vector3& position)
	{
		m_position = position;
	}
	void SetStartDiving(bool isStartDiving)
	{
		m_isStartDiving = isStartDiving;
	}
	void SetStartHp(int hp)
	{
		m_startHp = hp;
	}
	const Vector3& GetForward() const
	{
		return m_forward;
	}
	EnState GetState() const
	{
		return m_state;
	}
	bool IsDiving() const
	{
		return m_state == enState_Dive;
	}
	bool IsSwitching() const
	{
		return m_cameraBlend != (IsDiving() ? 1.0f : 0.0f);
	}
	bool IsUnderground() const
	{
		return IsSwitching() ? !IsDiving() : IsDiving();
	}
	bool IsWorldPaused() const
	{
		return (IsSwitching() && !IsDead()) || m_isFrozen || m_hitStopTimer > 0.0f;
	}
	void AddCameraShake(float trauma)
	{
		m_camera.AddShake(IsUnderground() ? trauma * 0.5f : trauma);
	}
	void StartHitStop(float time)
	{
		if (m_isCutscene) {
			return;
		}
		m_hitStopTimer = max(m_hitStopTimer, time);
	}
	void Freeze()
	{
		m_isFrozen = true;
	}
	void SetCutscene(bool isCutscene)
	{
		m_isCutscene = isCutscene;
		m_hitStopTimer = 0.0f;
	}
	bool IsCutscene() const
	{
		return m_isCutscene;
	}
	bool IsUnderView() const
	{
		float progress = GetSwitchProgress();
		return IsDiving() ? progress >= SWITCH_CUT : progress < SWITCH_CUT;
	}
	float GetLean() const
	{
		return m_lean;
	}
	float GetDivePitch() const
	{
		return m_divePitch;
	}
	const Vector3& GetLeanOffset() const
	{
		return m_leanOffset;
	}
	Vector3 GetLookDirection() const;
	bool CanShoot() const;
	int GetAmmo() const
	{
		return m_ammo;
	}
	int GetMaxAmmo() const;
	bool IsReloading() const
	{
		return m_isReloading;
	}
	int GetHp() const
	{
		return m_hp;
	}
	int GetMaxHp() const;
	bool IsDead() const
	{
		return m_hp <= 0;
	}
	void Damage(int amount);
	bool HitTest(const Vector3& start, const Vector3& end, float radius) const;
	bool IsBodyPoint(const Vector3& point) const;
	bool IsMoving() const
	{
		return m_isMoving;
	}
	bool IsAiming() const
	{
		return m_aimBlend > 0.0f;
	}
	float GetAimRate() const;
	float GetSwitchProgress() const;
	float GetSwitchDarkness() const;
	Vector3 GetMuzzlePosition() const;
	bool ConsumeShotFlag()
	{
		bool isShot = m_isShot;
		m_isShot = false;
		return isShot;
	}
	bool ConsumeSurfaceBlockedFlag()
	{
		bool isBlocked = m_isSurfaceBlocked;
		m_isSurfaceBlocked = false;
		return isBlocked;
	}

private:
	void UpdateDamage();
	void UpdateState();
	CharacterController& GetCharaCon();
	void SetDiveBody(bool isDive);
	bool HasHeadroom() const;
	bool IsDiveHeadBlocked(const Vector3& from, const Vector3& to) const;
	Vector3 LimitDiveMove(const Vector3& from, const Vector3& to) const;
	bool HasCeilingAbove(const Vector3& position) const;
	void UpdateAim();
	void UpdateDiveMoveSound();
	bool UpdateShotTrigger();
	void UpdateDiveTrail();
	void UpdateReload();
	void Shoot();
	void Rotate();
	void UpdateAxes();
	void Move();
	void UpdateSwitch();
	void UpdateGun();
	void UpdateMound();
	void UpdateLean();

	CharacterController m_charaCon;
	CharacterController m_diveCharaCon;
	bool m_isDiveBody = false;
	bool m_isSurfaceBlocked = false;
	SphereCollider m_headroomCollider;
	SphereCollider m_diveHeadCollider;
	PlayerCamera m_camera;
	float m_hitStopTimer = 0.0f;
	ModelRender m_gunModel;
	ModelRender m_moundModel;
	SandSplash m_sandSplash;
	EnState m_state = enState_Surface;
	Vector3 m_position = Vector3::Zero;
	Vector3 m_safePosition = Vector3::Zero;
	Vector3 m_moveSpeed = Vector3::Zero;
	Vector3 m_forward = Vector3::AxisZ;
	Vector3 m_right = Vector3::AxisX;
	float m_yaw = 0.0f;
	float m_pitch = 0.0f;
	float m_cameraBlend = 0.0f;
	float m_shotCooldown = 0.0f;
	int m_ammo = 0;
	bool m_isReloading = false;
	float m_reloadTimer = 0.0f;
	bool m_isGunVisible = true;
	int m_hp = 1;
	int m_startHp = -1;
	float m_invincibleTimer = 0.0f;
	bool m_isMoving = false;
	bool m_isShot = false;
	float m_gunKick = 0.0f;
	float m_gunBobPhase = 0.0f;
	float m_gunBobWeight = 0.0f;
	float m_gunRaise = 0.0f;
	bool m_isRaiseSoundPending = false;
	bool m_wasAiming = false;
	bool m_isShotTriggerHeld = false;
	float m_shotTriggerReleaseTimer = 0.0f;
	float m_diveTrailTimer = 0.0f;
	SoundSource* m_diveMoveSound = nullptr;
	float m_gunSwayYaw = 0.0f;
	float m_gunSwayPitch = 0.0f;
	float m_lastYaw = 0.0f;
	float m_lastPitch = 0.0f;
	float m_moundPhase = 0.0f;
	float m_moundMoveWeight = 0.0f;
	bool m_isMoundVisible = false;
	bool m_isSurfaceBurstDone = true;
	float m_aimBlend = 0.0f;
	Vector3 m_gunPosition = Vector3::Zero;
	Quaternion m_gunRotation = Quaternion::Identity;
	bool m_isStartDiving = false;
	float m_lean = 0.0f;
	float m_leanInput = 0.0f;
	float m_leanSide = 0.0f;
	float m_divePitch = 0.0f;
	bool m_isFrozen = false;
	bool m_isCutscene = false;
	Vector3 m_leanOffset = Vector3::Zero;

};
