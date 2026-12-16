#include "stdafx.h"
#include "Soldier.h"
#include "Player.h"
#include "EnemyBullet.h"
#include "Rocket.h"
#include "EffectManager.h"
#include "SoundList.h"
#include "MathUtil.h"
#include "HitUtil.h"
#include "ObjectNames.h"

namespace
{
	const char* const MODEL_PATH = "Assets/modelData/SwatSoldier.tkm";
	const char* const ANIMATION_PATHS[] = {
		"Assets/animData/Swat_Idle.tka",
		"Assets/animData/Swat_Walk.tka",
		"Assets/animData/Swat_Shoot.tka",
		"Assets/animData/Swat_Death.tka",
		"Assets/animData/Swat_Look.tka",
		"Assets/animData/Swat_Aim.tka",
		"Assets/animData/Swat_AimWalk.tka",
		"Assets/animData/Swat_Run.tka",
		"Assets/animData/Swat_Back.tka",
		"Assets/animData/Swat_StrafeL.tka",
		"Assets/animData/Swat_StrafeR.tka",
		"Assets/animData/Swat_Hit.tka",
		"Assets/animData/Swat_AimIdle.tka",
		"Assets/animData/Swat_CrouchAim.tka",
	};
	const char* const SHIELD_SOLDIER_MODEL_PATH = "Assets/modelData/SwatShield.tkm";
	const char* const SHIELD_ANIMATION_PATHS[] = {
		"Assets/animData/SwatShield_Idle.tka",
		"Assets/animData/SwatShield_Walk.tka",
		"Assets/animData/SwatShield_Shoot.tka",
		"Assets/animData/SwatShield_Death.tka",
		"Assets/animData/SwatShield_Look.tka",
		"Assets/animData/SwatShield_Aim.tka",
		"Assets/animData/SwatShield_AimWalk.tka",
		"Assets/animData/SwatShield_Walk.tka",
		"Assets/animData/SwatShield_AimWalk.tka",
		"Assets/animData/SwatShield_AimWalk.tka",
		"Assets/animData/SwatShield_AimWalk.tka",
		"Assets/animData/SwatShield_Aim.tka",
		"Assets/animData/SwatShield_Aim.tka",
		"Assets/animData/SwatShield_Aim.tka",
	};
	const char* const CAPTAIN_MODEL_PATH = "Assets/modelData/CaptainMesh.tkm";
	const char* const CAPTAIN_ANIMATION_PATHS[] = {
		"Assets/animData/Captain_Idle.tka",
		"Assets/animData/Captain_Walk.tka",
		"Assets/animData/Captain_Shoot.tka",
		"Assets/animData/Captain_Death.tka",
		"Assets/animData/Captain_Look.tka",
		"Assets/animData/Captain_Aim.tka",
		"Assets/animData/Captain_AimWalk.tka",
		"Assets/animData/Captain_Run.tka",
		"Assets/animData/Captain_Back.tka",
		"Assets/animData/Captain_StrafeL.tka",
		"Assets/animData/Captain_StrafeR.tka",
		"Assets/animData/Captain_Hit.tka",
		"Assets/animData/Captain_AimIdle.tka",
		"Assets/animData/Captain_CrouchAim.tka",
	};
	const wchar_t* const MUZZLE_BONE = L"SoldierMuzzle";
	const wchar_t* const CAPTAIN_MUZZLE_BONE = L"CaptainMuzzle";
	const wchar_t* const SHIELD_MOUNT_BONE = L"ShieldMount";
	const float DEATH_ANIMATION_TIME = 48.0f / 30.0f;
	const float DEATH_BLEND_TIME = 0.1f;
	const float STUCK_MOVE_RATE = 0.25f;
	const float STUCK_TIME = 0.5f;
	const float AVOID_TIME = 0.7f;
	const float AVOID_SPEED = 160.0f;
	const float AVOID_BACK_RATE = 0.35f;
	const int AVOID_GIVE_UP_COUNT = 3;
	const float AVOID_COUNT_RESET_TIME = 3.0f;
	const float MOVE_INTENT_THRESHOLD = 10.0f;
	const float ANIMATION_BLEND_TIME = 0.2f;
	const float COMBAT_BLEND_TIME = 0.12f;
	const float SHOOT_BLEND_TIME = 0.05f;
	const float WALK_ANIMATION_THRESHOLD = 10.0f;
	const float HIT_BLEND_TIME = 0.06f;
	const float RUN_THRESHOLD = 250.0f;
	const float FORWARD_DOT = 0.6f;
	const float ANIMATION_RATE_MIN = 0.7f;
	const float ANIMATION_RATE_MAX = 1.5f;
	struct MoveClipParam
	{
		float nativeSpeed;
		float cycleTime;
	};
	const MoveClipParam RUN_CLIP = { 380.0f, 20.0f / 30.0f };
	const MoveClipParam BACK_CLIP = { 120.0f, 38.0f / 30.0f };
	const MoveClipParam STRAFE_L_CLIP = { 150.0f, 31.0f / 30.0f };
	const MoveClipParam STRAFE_R_CLIP = { 130.0f, 43.0f / 30.0f };
	const MoveClipParam WALK_CLIP = { 140.0f, 32.0f / 30.0f };
	const float CAPSULE_RADIUS = 30.0f;
	const float CAPSULE_HEIGHT = 120.0f;
	const float CROUCH_HIT_HEIGHT = 62.0f;
	const float HIT_HEIGHT_SPEED = 480.0f;

	const float WALK_SPEED = 140.0f;
	const float ALERT_SPEED = 300.0f;
	const float TURN_SPEED = 220.0f;
	const float COMBAT_TURN_SPEED = 540.0f;
	const float TURN_MIN_SPEED = 90.0f;
	const float TURN_EASE = 9.0f;
	const float JITTER = 0.15f;
	const float ARRIVE_DISTANCE = 30.0f;
	const float PATROL_WAIT_TIME = 1.5f;

	const float EYE_HEIGHT = 165.0f;
	const float PLAYER_AIM_HEIGHT = 145.0f;
	const float SIGHT_RANGE = 1600.0f;
	const float SIGHT_HALF_ANGLE = 85.0f;
	const float SIGHT_RAY_MARGIN = 50.0f;
	const float SIGHT_RAY_START_MARGIN = 10.0f;
	const int SIGHT_RAY_RETRY_NUM = 4;
	const float SIGHT_CHARACTER_MARGIN = 5.0f;
	const float SIGHT_CHARACTER_SKIP = 70.0f;
	const float SENSE_RANGE = 450.0f;
	const float SENSE_HALF_ANGLE = 100.0f;
	const float SUSPICION_TIME = 5.0f;
	const float SUSPICION_DECAY = 0.5f;
	const float APPROACH_SPEED = 110.0f;
	const float APPROACH_STOP_DISTANCE = 130.0f;
	const float APPROACH_LOOK_ANGLE = 45.0f;
	const float APPROACH_LOOK_SPEED = 2.2f;
	const float DIVING_AIM_HEIGHT = 20.0f;
	const float REACTION_TIME_MIN = 0.25f;
	const float REACTION_TIME_RANGE = 0.45f;
	const float LOST_TIME = 2.0f;
	const float ALERT_LOOK_TIME = 3.0f;
	const float ALERT_LOOK_HOLD_MIN = 0.6f;
	const float ALERT_LOOK_HOLD_RANGE = 0.8f;
	const float NEIGHBOR_ALERT_RANGE = 1200.0f;
	const float NEIGHBOR_ALERT_DELAY_MIN = 0.3f;
	const float NEIGHBOR_ALERT_DELAY_RANGE = 0.5f;
	const float ALERT_LOOK_ANGLE = 70.0f;

	const float FIRST_SHOT_DELAY = 0.5f;
	const float SHOT_VOLUME = 0.5f;
	const float SHOT_SOUND_RANGE = 3500.0f;
	const float ALERT_VOLUME = 0.9f;
	const float ALERT_SOUND_RANGE = 3500.0f;
	const float STEP_INTERVAL = 0.533f;
	const float STEP_FIRST_RATE = 0.3f;
	const float STEP_VOLUME = 0.8f;
	const float STEP_SOUND_RANGE = 1600.0f;
	const float SHOT_FACING_ANGLE = 20.0f;
	const float SHOT_SPREAD = 0.035f;
	const int SHOT_DAMAGE = 10;
	const int SHIELD_SHOT_DAMAGE = 12;
	const int CAPTAIN_SHOT_DAMAGE = 15;
	const int BURST_MIN = 2;
	const int BURST_RANGE = 2;
	const float BURST_SHOT_INTERVAL = 0.13f;
	const float BURST_PAUSE_RATE = 1.4f;
	const float BURST_PAUSE_RANDOM = 0.6f;
	const float MISS_OFFSET_MIN = 55.0f;
	const float MISS_OFFSET_RANGE = 40.0f;
	const float STAGGER_TIME = 0.45f;
	const float STAGGER_IMMUNE_TIME = 1.2f;
	const float STAGGER_TURN_RATE = 0.6f;
	const float FLINCH_ANGLE = 12.0f;
	const float FLINCH_RECOVER_SPEED = 7.0f;
	const float STAGGER_SHOT_DELAY = 0.35f;
	const float STEADY_RATE = 0.35f;
	const float CROUCH_EYE_HEIGHT = 110.0f;
	const float CROUCH_MUZZLE_HEIGHT = 92.0f;
	const float DIVE_SHOOT_TIME_MIN = 0.6f;
	const float DIVE_SHOOT_TIME_RANGE = 0.5f;
	const float DIVE_SHOOT_TRACK_TIME = 0.5f;
	const float RUSH_SPEED = 380.0f;
	const float RUSH_STOP_MIN = 260.0f;
	const float RUSH_STOP_RANGE = 140.0f;
	const float RUSH_PUSH_STOP = 140.0f;
	const float RUSH_STOP_AIM_DELAY = 0.35f;
	const float RUSH_AIM_DISTANCE = 900.0f;
	const float RUSH_AIM_WALK_SPEED = 190.0f;
	const float REENGAGE_REACTION_RATE = 0.35f;
	const float RUSH_CHECK_INTERVAL = 0.5f;
	const float RUSH_CHECK_DISTANCE = 250.0f;
	const float MOVING_SHOT_SPREAD = 0.07f;
	const float RUSHER_LOST_TIME = 1.2f;
	const float CAUTIOUS_LOST_TIME = 6.0f;
	const float AMBUSHER_LOST_TIME = 4.0f;
	const float MUZZLE_HEIGHT = 152.0f;
	const float MUZZLE_FORWARD = 62.0f;
	const float MUZZLE_RIGHT = -6.0f;
	const float ENEMY_FLASH_SCALE = 1.1f;

	const float ATTACK_MOVE_TIMEOUT = 2.0f;
	const float ATTACK_HOLD_TIME_MIN = 1.4f;
	const float ATTACK_HOLD_TIME_RANGE = 1.2f;
	const float ATTACK_FIRST_HOLD_TIME = 1.0f;
	const float ATTACK_RETRY_TIME = 0.5f;
	const float ATTACK_REAIM_DELAY = 0.1f;
	const float ATTACK_RADIAL_LIMIT = 200.0f;
	const float ATTACK_FLOOR_RAY_UP = 150.0f;
	const float ATTACK_FLOOR_RAY_DOWN = 300.0f;
	const float ATTACK_FLOOR_HEIGHT_LIMIT = 60.0f;
	const float ATTACK_PATH_HEIGHT = 60.0f;

	const float MARK_HEIGHT = 215.0f;
	const float MARK_SCALE = 1.3f;
	const float MARK_POP_TIME = 0.25f;
	const float MARK_HALF_WIDTH = 10.0f;
	const Vector4 MARK_ALERT_COLOR = { 1.0f, 0.85f, 0.25f, 1.0f };
	const Vector4 MARK_ATTACK_COLOR = { 1.0f, 0.25f, 0.2f, 1.0f };
	const Vector4 MARK_SHADOW_COLOR = { 0.0f, 0.0f, 0.0f, 0.6f };
	const float MARK_SUSPICION_BLEND = 0.7f;

	struct TypeParam
	{
		int maxHp;
		float modelScale;
		float shotInterval;
		float preferredDistance;
		float strafeMin;
		float strafeRange;
		float attackMoveSpeed;
	};
	const TypeParam TYPE_PARAMS[] = {
		{ 75, 1.0f, 1.1f, 700.0f, 150.0f, 150.0f, 220.0f },
		{ 150, 1.0f, 1.5f, 380.0f, 40.0f, 60.0f, 150.0f },
		{ 250, 1.0f, 0.9f, 650.0f, 150.0f, 150.0f, 220.0f },
	};

	const char* const SHIELD_MODEL_PATH = "Assets/modelData/Prop_RiotShield.tkm";
	const float SHIELD_FORWARD = 42.0f;
	const float SHIELD_SIDE = -14.0f;
	const float SHIELD_HEIGHT = 28.0f;
	const Vector3 SHIELD_BOX_HALF = { 31.0f, 56.0f, 4.5f };
	const float SHIELD_BOX_CENTER_Z = -3.2f;
	const float SHIELD_DROP_FORWARD = 60.0f;
	const float SHIELD_DROP_HEIGHT = 3.0f;

	const wchar_t* const CAPTAIN_ROCKET_BONE = L"CaptainRocket";
	const float ROCKET_AIM_TIME = 0.8f;
	const float ROCKET_RELOAD_TIME = 5.0f;
	const int ROCKET_DAMAGE = 35;
	const float ROCKET_AIM_DROP = 70.0f;
	const float ROCKET_SPREAD = 0.02f;
	const float ROCKET_SPAWN_FORWARD = 15.0f;
	const float ROCKET_FLASH_SCALE = 2.4f;
	const float ROCKET_BACKBLAST_SCALE = 3.2f;
	const float ROCKET_BACKBLAST_BACK = 110.0f;
	const float ROCKET_SHOT_VOLUME = 1.0f;
	const float ROCKET_HIDE_SCALE = 0.001f;
	const Vector3 AIM_LIGHT_COLOR = { 3.0f, 0.3f, 0.15f };
	const char* const AIM_GLOW_MODEL_PATH = "Assets/modelData/FxFireball.tkm";
	const char* const AIM_GLOW_SHADER_PATH = "Assets/shader/FxGlow.fx";
	const Vector3 AIM_GLOW_COLOR = { 1.0f, 0.12f, 0.06f };
	const Vector3 AIM_GLOW_LAST_COLOR = { 1.0f, 0.85f, 0.7f };
	const float AIM_GLOW_LAST_TIME = 0.15f;
	const float AIM_GLOW_SIZE_MIN = 30.0f;
	const float AIM_GLOW_SIZE_MAX = 70.0f;
	const float AIM_GLOW_SCREEN_RATE = 0.035f;
	const float AIM_BLINK_START = 2.0f;
	const float AIM_BLINK_END = 8.0f;
	const float AIM_GLOW_FORWARD = 6.0f;
	const float FX_PLATE_SIZE = 20.0f;
	const float FX_OPPOSITE_DOT = -0.999f;
	const float AIM_LIGHT_RANGE = 260.0f;
	const float AIM_LIGHT_POW = 1.5f;
	const float AIM_LIGHT_MIN = 0.25f;
	const float AIM_LIGHT_PULSE = 0.45f;

	const float COVER_SEARCH_INTERVAL = 1.5f;
	const float COVER_RETRY_DELAY = 2.0f;
	const float COVER_RADII[] = { 200.0f, 340.0f };
	const int COVER_DIRECTION_NUM = 16;
	const float COVER_MIN_PLAYER_DISTANCE = 350.0f;
	const float COVER_MOVE_TIMEOUT = 3.0f;
	const float COVER_HIDE_TIME_MIN = 1.0f;
	const float COVER_HIDE_TIME_RANGE = 1.0f;
	const float LEAN_STEP = 80.0f;
	const float LEAN_SPEED = 170.0f;
	const float LEAN_ANGLE = 20.0f;
	const wchar_t* const LEAN_PIVOT_BONE = L"mixamorig:Spine";
	const float LEAN_BLEND_SPEED = 8.0f;
	const int LEAN_SHOTS_MIN = 2;
	const int LEAN_SHOTS_RANGE = 2;
	const float LEAN_SHOT_INTERVAL = 0.45f;
	const float LEAN_FIRST_SHOT_DELAY = 0.25f;
	const float LEAN_SHOOT_TIMEOUT = 2.5f;
	const float STEP_ARRIVE_DISTANCE = 8.0f;

	const TypeParam& GetTypeParam(Soldier::EnType type)
	{
		return TYPE_PARAMS[type];
	}

	float AngleDiff(float from, float to)
	{
		float diff = fmodf(to - from + 540.0f, 360.0f) - 180.0f;
		return diff;
	}

	float RandomRange(float range)
	{
		return (static_cast<float>(rand()) / RAND_MAX * 2.0f - 1.0f) * range;
	}

	float Random01()
	{
		return static_cast<float>(rand()) / RAND_MAX;
	}

}

Soldier::Soldier()
{
}

Soldier::~Soldier()
{
}

void Soldier::OnStart()
{
	bool isShield = m_type == enType_Shield;
	bool isCaptain = m_type == enType_Captain;
	const char* const* animationPaths = isShield ? SHIELD_ANIMATION_PATHS : (isCaptain ? CAPTAIN_ANIMATION_PATHS : ANIMATION_PATHS);
	const char* modelPath = isShield ? SHIELD_SOLDIER_MODEL_PATH : (isCaptain ? CAPTAIN_MODEL_PATH : MODEL_PATH);
	for (int i = 0; i < enAnimationClip_Num; i++) {
		m_animationClips[i].Load(animationPaths[i]);
		m_animationClips[i].SetLoopFlag(i != enAnimationClip_Shoot && i != enAnimationClip_Death && i != enAnimationClip_Hit);
	}
	const TypeParam& param = GetTypeParam(m_type);
	InitBase(modelPath, param.maxHp, CAPSULE_RADIUS, CAPSULE_HEIGHT, m_animationClips, enAnimationClip_Num);
	m_modelScale = param.modelScale;
	m_jitter = 1.0f + RandomRange(JITTER);
	m_reactionTime = REACTION_TIME_MIN + Random01() * REACTION_TIME_RANGE;
	m_isSteady = m_type == enType_Captain || Random01() < STEADY_RATE;
	if (m_type != enType_Normal) {
		m_personality = enPersonality_Rifleman;
	}
	switch (m_personality) {
	case enPersonality_Rusher:
		m_isSteady = true;
		m_reactionTime = 0.12f + Random01() * 0.15f;
		break;
	case enPersonality_Cautious:
		m_reactionTime = 0.5f + Random01() * 0.3f;
		break;
	case enPersonality_Ambusher:
		m_reactionTime = 0.1f + Random01() * 0.1f;
		break;
	default:
		break;
	}
	m_rushStop = RUSH_STOP_MIN + Random01() * RUSH_STOP_RANGE;
	m_waitTimer = Random01() * PATROL_WAIT_TIME;
	m_muzzleBoneId = m_model.FindBoneID(isCaptain ? CAPTAIN_MUZZLE_BONE : MUZZLE_BONE);
	m_leanPivotBoneId = m_model.FindBoneID(LEAN_PIVOT_BONE);
	if (m_leanPivotBoneId >= 0) {
		InitLeanBones(m_model.GetBone(m_leanPivotBoneId));
	}
	if (isShield) {
		m_shieldMountBoneId = m_model.FindBoneID(SHIELD_MOUNT_BONE);
		InitShield();
	}
	if (isCaptain) {
		m_rocketBoneId = m_model.FindBoneID(CAPTAIN_ROCKET_BONE);
		m_aimLight = std::make_unique<PointLight>();
		m_aimLight->Init();
		m_aimLight->SetColor(Vector3::Zero);
		m_aimLight->SetRange(AIM_LIGHT_RANGE);
		m_aimLight->SetAffectPowParam(AIM_LIGHT_POW);
		m_aimLight->Update();
		ModelInitData glowData;
		glowData.m_tkmFilePath = AIM_GLOW_MODEL_PATH;
		glowData.m_fxFilePath = AIM_GLOW_SHADER_PATH;
		glowData.m_vsEntryPointFunc = "VSMain";
		glowData.m_psEntryPointFunc = "PSMain";
		glowData.m_expandConstantBuffer = &m_aimGlowColor;
		glowData.m_expandConstantBufferSize = sizeof(m_aimGlowColor);
		glowData.m_alphaBlendMode = AlphaBlendMode_Add;
		glowData.m_isDepthWrite = false;
		glowData.m_cullMode = D3D12_CULL_MODE_NONE;
		m_aimGlow.Init(glowData);
	}
	m_player = FindGO<Player>(ObjectName::PLAYER);
	m_rotation.SetRotationDegY(m_yaw);
	m_deathAnimationTime = DEATH_ANIMATION_TIME;
	m_prevPosition = m_position;

	m_mark.SetFontType(enFontType::Bold);
	m_mark.SetScale(MARK_SCALE);
	m_mark.SetShadowParam(true, 2.0f, MARK_SHADOW_COLOR);
}

void Soldier::UpdateAlive()
{
	float deltaTime = g_gameTime->GetFrameDeltaTime();
	if (m_isShieldHit) {
		m_isShieldHit = false;
		OnDamage();
	}
	UpdateStuck(deltaTime);
	m_moveSpeed.x = 0.0f;
	m_moveSpeed.z = 0.0f;

	bool isPlayerUnderground = m_player != nullptr && m_player->IsUnderground();
	if (m_wasPlayerUnderground && !isPlayerUnderground) {
		m_missBurst = true;
	}
	if (!m_wasPlayerUnderground && isPlayerUnderground && m_state == enState_Attack && m_lostTimer < DIVE_SHOOT_TRACK_TIME) {
		m_diveShootTimer = DIVE_SHOOT_TIME_MIN + Random01() * DIVE_SHOOT_TIME_RANGE;
	}
	m_wasPlayerUnderground = isPlayerUnderground;
	m_isCrouching = false;
	UpdatePendingAlert(deltaTime);

	if (m_staggerImmuneTimer > 0.0f) {
		m_staggerImmuneTimer -= deltaTime;
	}
	if (m_staggerTimer > 0.0f) {
		m_staggerTimer -= deltaTime;
		bool canSee = m_player != nullptr && !isPlayerUnderground;
		TurnTo(canSee ? m_player->GetPosition() : m_lastKnownPosition, deltaTime * STAGGER_TURN_RATE);
	}
	else {
		switch (m_state) {
		case enState_Patrol:
			UpdatePatrol(deltaTime);
			break;
		case enState_Alert:
			UpdateAlert(deltaTime);
			break;
		case enState_Attack:
			UpdateAttack(deltaTime);
			break;
		}
	}

	UpdateRocket(deltaTime);
	UpdateAvoid(deltaTime);
	m_lastMoveIntent = sqrtf(m_moveSpeed.x * m_moveSpeed.x + m_moveSpeed.z * m_moveSpeed.z);
	UpdateLean(deltaTime);
	UpdateAnimation();
	UpdateHitHeight(deltaTime);
	UpdateMark(deltaTime);
	UpdateShield();
	ApplyUpperLean();
}

void Soldier::UpdateAnimation()
{
	float speed = sqrtf(m_moveSpeed.x * m_moveSpeed.x + m_moveSpeed.z * m_moveSpeed.z);
	bool isMoving = speed > WALK_ANIMATION_THRESHOLD;
	if (m_isShooting) {
		if (m_model.IsPlayingAnimation() && !isMoving && m_staggerTimer <= 0.0f) {
			return;
		}
		m_isShooting = false;
	}

	bool isCombat = m_state == enState_Attack;
	bool isShield = m_type == enType_Shield;
	EnAnimationClip next = enAnimationClip_Idle;
	float animationSpeed = m_jitter;
	float stepInterval = 0.0f;
	float blendTime = isCombat ? COMBAT_BLEND_TIME : ANIMATION_BLEND_TIME;
	if (m_staggerTimer > 0.0f && !isShield) {
		next = enAnimationClip_Hit;
		animationSpeed = 1.0f;
		blendTime = HIT_BLEND_TIME;
	}
	else if (isMoving) {
		next = ChooseMoveClip(speed, animationSpeed, stepInterval);
	}
	else if (m_isCrouching && !isShield) {
		next = enAnimationClip_CrouchAim;
	}
	else if (m_state == enState_Alert) {
		next = enAnimationClip_Look;
	}
	else if (isCombat) {
		next = isShield ? enAnimationClip_Aim : enAnimationClip_AimIdle;
	}
	if (next != m_currentAnimation) {
		m_model.PlayAnimation(next, blendTime);
		m_currentAnimation = next;
	}
	m_model.SetAnimationSpeed(animationSpeed);
	UpdateFootstep(stepInterval > 0.0f, animationSpeed, stepInterval);
}

void Soldier::UpdateHitHeight(float deltaTime)
{
	float target = m_currentAnimation == enAnimationClip_CrouchAim ? CROUCH_HIT_HEIGHT : CAPSULE_HEIGHT;
	float step = HIT_HEIGHT_SPEED * deltaTime;
	float height = GetHitHeight();
	SetHitHeight(height + MathUtil::Clamp(target - height, -step, step));
}

Soldier::EnAnimationClip Soldier::ChooseMoveClip(float speed, float& animationSpeed, float& stepInterval) const
{
	const MoveClipParam* param = &WALK_CLIP;
	EnAnimationClip clip = enAnimationClip_Walk;
	if (m_state == enState_Attack) {
		Vector3 move = { m_moveSpeed.x, 0.0f, m_moveSpeed.z };
		move.Normalize();
		float yawRad = Math::DegToRad(m_yaw);
		Vector3 forward = { sinf(yawRad), 0.0f, cosf(yawRad) };
		Vector3 side = { cosf(yawRad), 0.0f, -sinf(yawRad) };
		float forwardDot = move.Dot(forward);
		if (forwardDot >= FORWARD_DOT) {
			clip = speed >= RUN_THRESHOLD ? enAnimationClip_Run : enAnimationClip_AimWalk;
			param = speed >= RUN_THRESHOLD ? &RUN_CLIP : &WALK_CLIP;
		}
		else if (forwardDot <= -FORWARD_DOT) {
			clip = enAnimationClip_Back;
			param = &BACK_CLIP;
		}
		else if (move.Dot(side) > 0.0f) {
			clip = enAnimationClip_StrafeL;
			param = &STRAFE_L_CLIP;
		}
		else {
			clip = enAnimationClip_StrafeR;
			param = &STRAFE_R_CLIP;
		}
		if (m_type == enType_Shield) {
			param = &WALK_CLIP;
		}
	}
	else if (speed >= RUN_THRESHOLD) {
		clip = enAnimationClip_Run;
		param = m_type == enType_Shield ? &WALK_CLIP : &RUN_CLIP;
	}
	animationSpeed = MathUtil::Clamp(speed / param->nativeSpeed, ANIMATION_RATE_MIN, ANIMATION_RATE_MAX);
	stepInterval = param->cycleTime * 0.5f;
	return clip;
}

void Soldier::UpdateFootstep(bool isWalking, float animationSpeed, float stepInterval)
{
	if (!isWalking) {
		m_stepTimer = STEP_INTERVAL * STEP_FIRST_RATE;
		return;
	}
	m_stepTimer -= g_gameTime->GetFrameDeltaTime() * animationSpeed;
	if (m_stepTimer > 0.0f) {
		return;
	}
	m_stepTimer += stepInterval;
	SoundList::PlayAt(SoundId::SoldierStep, STEP_VOLUME, m_position, STEP_SOUND_RANGE);
}

void Soldier::UpdateStuck(float deltaTime)
{
	Vector3 moved = m_position - m_prevPosition;
	moved.y = 0.0f;
	m_prevPosition = m_position;
	if (m_lastMoveIntent > MOVE_INTENT_THRESHOLD && m_avoidTimer <= 0.0f
		&& moved.Length() < m_lastMoveIntent * deltaTime * STUCK_MOVE_RATE) {
		m_stuckTimer += deltaTime;
		m_freeTimer = 0.0f;
		return;
	}
	m_stuckTimer = 0.0f;
	m_freeTimer += deltaTime;
	if (m_freeTimer >= AVOID_COUNT_RESET_TIME) {
		m_avoidCount = 0;
	}
}

void Soldier::UpdateAvoid(float deltaTime)
{
	if (m_avoidTimer > 0.0f) {
		m_avoidTimer -= deltaTime;
		m_moveSpeed.x = m_avoidDirection.x * AVOID_SPEED;
		m_moveSpeed.z = m_avoidDirection.z * AVOID_SPEED;
		TurnToYaw(MathUtil::YawFromDirection(m_avoidDirection), deltaTime);
		return;
	}
	if (m_stuckTimer < STUCK_TIME) {
		return;
	}

	m_stuckTimer = 0.0f;
	m_avoidCount++;
	if (m_avoidCount >= AVOID_GIVE_UP_COUNT) {
		m_avoidCount = 0;
		GiveUpMove();
		return;
	}

	Vector3 forward = GetForward();
	Vector3 right = { forward.z, 0.0f, -forward.x };
	float side = (m_avoidCount % 2 == 1) ? 1.0f : -1.0f;
	m_avoidDirection = right * side - forward * AVOID_BACK_RATE;
	m_avoidDirection.Normalize();
	m_avoidTimer = AVOID_TIME;
}

void Soldier::GiveUpMove()
{
	if (m_state == enState_Attack && m_isAttackMoving) {
		m_isAttackMoving = false;
		m_attackTimer = ATTACK_RETRY_TIME;
		return;
	}
	if (m_state == enState_Alert) {
		m_lastKnownPosition = m_position;
		return;
	}
	if (m_state == enState_Patrol && !m_patrolPoints.empty()) {
		AdvancePatrolPoint();
	}
}

void Soldier::AdvancePatrolPoint()
{
	m_patrolIndex = (m_patrolIndex + 1) % static_cast<int>(m_patrolPoints.size());
	m_waitTimer = PATROL_WAIT_TIME * (0.6f + Random01() * 0.8f);
}

void Soldier::UpdatePatrol(float deltaTime)
{
	if (CanSeePlayer()) {
		TurnTo(m_player->GetPosition(), deltaTime);
		m_reactionTimer += deltaTime;
		if (m_reactionTimer >= GetReactionTime()) {
			ChangeState(enState_Attack);
		}
		return;
	}
	m_reactionTimer = 0.0f;

	if (CanSensePlayer()) {
		m_lastKnownPosition = m_player->GetPosition();
		ChangeState(enState_Alert);
		return;
	}
	if (m_personality == enPersonality_Ambusher) {
		m_isCrouching = true;
		return;
	}
	float walkSpeed = WALK_SPEED * m_jitter;

	if (m_patrolPoints.empty()) {
		return;
	}
	if (m_waitTimer > 0.0f) {
		m_waitTimer -= deltaTime;
		return;
	}
	if (MoveTo(m_patrolPoints[m_patrolIndex], walkSpeed)) {
		AdvancePatrolPoint();
	}
	else {
		TurnTo(m_patrolPoints[m_patrolIndex], deltaTime);
	}
}

void Soldier::UpdateAlert(float deltaTime)
{
	if (CanSeePlayer()) {
		TurnTo(m_player->GetPosition(), deltaTime);
		m_reactionTimer += deltaTime;
		if (m_reactionTimer >= GetReactionTime() * 0.5f) {
			ChangeState(enState_Attack);
		}
		return;
	}
	m_reactionTimer = 0.0f;

	if (CanSensePlayer()) {
		m_lastKnownPosition = m_player->GetPosition();
		m_alertTimer = 0.0f;
		m_suspicion += deltaTime;
		if (m_suspicion >= SUSPICION_TIME) {
			ChangeState(enState_Attack);
			return;
		}
		if (m_personality == enPersonality_Ambusher) {
			m_isCrouching = true;
			TurnTo(m_lastKnownPosition, deltaTime);
		}
		else {
			ApproachLookingAround(m_lastKnownPosition, deltaTime);
		}
		return;
	}
	m_suspicion = MathUtil::Clamp(m_suspicion - SUSPICION_DECAY * deltaTime, 0.0f, SUSPICION_TIME);

	float searchSpeed = m_personality == enPersonality_Cautious ? WALK_SPEED * m_jitter : ALERT_SPEED * m_jitter;
	if (m_personality == enPersonality_Ambusher) {
		m_isCrouching = true;
	}
	else if (!MoveTo(m_lastKnownPosition, searchSpeed)) {
		TurnTo(m_lastKnownPosition, deltaTime);
		return;
	}

	if (m_alertTimer <= 0.0f) {
		m_lookYaw = m_yaw;
		m_lookTimer = 0.0f;
	}
	m_alertTimer += deltaTime;
	m_lookTimer -= deltaTime;
	if (m_lookTimer <= 0.0f) {
		m_lookYaw = m_yaw + RandomRange(ALERT_LOOK_ANGLE + 40.0f);
		m_lookTimer = ALERT_LOOK_HOLD_MIN + Random01() * ALERT_LOOK_HOLD_RANGE;
	}
	TurnToYaw(m_lookYaw, deltaTime);
	if (m_alertTimer >= ALERT_LOOK_TIME * m_jitter) {
		ChangeState(enState_Patrol);
	}
}

void Soldier::UpdateAttack(float deltaTime)
{
	if (m_player == nullptr || m_player->IsDead()) {
		ChangeState(enState_Patrol);
		return;
	}

	bool isTracking = CanSeePlayer() || CanSensePlayer();
	if (isTracking) {
		m_lastKnownPosition = m_player->GetPosition();
		m_lostTimer = 0.0f;
	}
	else {
		m_lostTimer += deltaTime;
		if (m_lostTimer >= GetLostTime()) {
			ChangeState(enState_Alert);
			return;
		}
	}

	if (m_diveShootTimer > 0.0f) {
		UpdateDiveShoot(deltaTime);
		return;
	}
	if (m_type == enType_Captain || m_personality == enPersonality_Cautious) {
		UpdateCoverAttack(deltaTime, isTracking);
		return;
	}
	if (m_personality == enPersonality_Rusher) {
		UpdateRushAttack(deltaTime, isTracking);
		return;
	}
	if (m_personality == enPersonality_Ambusher) {
		UpdateAmbushAttack(deltaTime, isTracking);
		return;
	}
	UpdateAttackStrafe(deltaTime, isTracking);
}

float Soldier::GetReactionTime() const
{
	return m_hasEngaged ? m_reactionTime * REENGAGE_REACTION_RATE : m_reactionTime;
}

float Soldier::GetLostTime() const
{
	switch (m_personality) {
	case enPersonality_Rusher:
		return RUSHER_LOST_TIME;
	case enPersonality_Cautious:
		return CAUTIOUS_LOST_TIME;
	case enPersonality_Ambusher:
		return AMBUSHER_LOST_TIME;
	default:
		return LOST_TIME;
	}
}

bool Soldier::IsPlayerVulnerable() const
{
	return m_player->IsReloading() || m_player->GetAmmo() == 0 || m_player->IsUnderground();
}

void Soldier::UpdateDiveShoot(float deltaTime)
{
	m_diveShootTimer -= deltaTime;
	TurnTo(m_lastKnownPosition, deltaTime);
	m_isCrouching = m_personality == enPersonality_Ambusher;
	float targetYaw = MathUtil::YawFromDirection(m_lastKnownPosition - m_position);
	UpdateBurst(deltaTime, fabsf(AngleDiff(m_yaw, targetYaw)) <= SHOT_FACING_ANGLE);
}

void Soldier::UpdateRushAttack(float deltaTime, bool isTracking)
{
	TurnTo(m_lastKnownPosition, deltaTime);
	Vector3 toTarget = m_lastKnownPosition - m_position;
	toTarget.y = 0.0f;
	float distance = toTarget.Length();
	float stopDistance = IsPlayerVulnerable() ? RUSH_PUSH_STOP : m_rushStop;
	if (distance > stopDistance) {
		m_rushCheckTimer -= deltaTime;
		if (m_rushCheckTimer <= 0.0f) {
			m_rushCheckTimer = RUSH_CHECK_INTERVAL;
			toTarget.Normalize();
			Vector3 floor;
			m_canRush = IsReachable(m_position + toTarget * min(distance - stopDistance, RUSH_CHECK_DISTANCE), floor);
		}
		if (!m_canRush) {
			UpdateAttackStrafe(deltaTime, isTracking);
			return;
		}
		if (distance > RUSH_AIM_DISTANCE) {
			StepTo(m_lastKnownPosition, RUSH_SPEED * m_jitter);
			StopBurst(RUSH_STOP_AIM_DELAY);
			return;
		}
		StepTo(m_lastKnownPosition, RUSH_AIM_WALK_SPEED * m_jitter);
	}
	if (isTracking) {
		float targetYaw = MathUtil::YawFromDirection(m_lastKnownPosition - m_position);
		UpdateBurst(deltaTime, fabsf(AngleDiff(m_yaw, targetYaw)) <= SHOT_FACING_ANGLE);
	}
}

void Soldier::UpdateAmbushAttack(float deltaTime, bool isTracking)
{
	TurnTo(m_lastKnownPosition, deltaTime);
	m_isCrouching = true;
	if (isTracking) {
		float targetYaw = MathUtil::YawFromDirection(m_lastKnownPosition - m_position);
		UpdateBurst(deltaTime, fabsf(AngleDiff(m_yaw, targetYaw)) <= SHOT_FACING_ANGLE);
	}
}

void Soldier::UpdateAttackStrafe(float deltaTime, bool isTracking)
{
	m_attackTimer -= deltaTime;
	TurnTo(m_lastKnownPosition, deltaTime);
	if (m_isAttackMoving) {
		bool isArrived = StepTo(m_attackMoveTarget, GetTypeParam(m_type).attackMoveSpeed * m_jitter);
		if (isArrived || m_attackTimer <= 0.0f) {
			m_isAttackMoving = false;
			m_attackTimer = (ATTACK_HOLD_TIME_MIN + Random01() * ATTACK_HOLD_TIME_RANGE) * m_jitter;
			if (m_shotTimer < ATTACK_REAIM_DELAY) {
				m_shotTimer = ATTACK_REAIM_DELAY;
			}
		}
		return;
	}

	if (isTracking) {
		float targetYaw = MathUtil::YawFromDirection(m_lastKnownPosition - m_position);
		UpdateBurst(deltaTime, fabsf(AngleDiff(m_yaw, targetYaw)) <= SHOT_FACING_ANGLE);
	}
	if (m_attackTimer <= 0.0f && !m_isShooting && m_burstLeft <= 0) {
		if (ChooseAttackMove()) {
			m_isAttackMoving = true;
			m_attackTimer = ATTACK_MOVE_TIMEOUT;
		}
		else {
			m_attackTimer = ATTACK_RETRY_TIME;
		}
	}
}

bool Soldier::ChooseAttackMove()
{
	Vector3 toPlayer = m_lastKnownPosition - m_position;
	toPlayer.y = 0.0f;
	float distance = toPlayer.Length();
	if (distance < 1.0f) {
		return false;
	}
	toPlayer.Normalize();
	Vector3 side = { toPlayer.z, 0.0f, -toPlayer.x };
	const TypeParam& param = GetTypeParam(m_type);
	float radial = MathUtil::Clamp(distance - param.preferredDistance, -ATTACK_RADIAL_LIMIT, ATTACK_RADIAL_LIMIT);
	float strafe = param.strafeMin + Random01() * param.strafeRange;
	for (int i = 0; i < 2; i++) {
		float sign = i == 0 ? m_strafeSide : -m_strafeSide;
		Vector3 candidate = m_position + side * (strafe * sign) + toPlayer * radial;
		Vector3 floorPosition;
		if (IsReachable(candidate, floorPosition)) {
			m_attackMoveTarget = floorPosition;
			m_strafeSide = -sign;
			return true;
		}
	}
	return false;
}

bool Soldier::IsReachable(const Vector3& target, Vector3& floorPosition) const
{
	Vector3 rayTop = target;
	rayTop.y = m_position.y + ATTACK_FLOOR_RAY_UP;
	Vector3 rayBottom = target;
	rayBottom.y = m_position.y - ATTACK_FLOOR_RAY_DOWN;
	if (!PhysicsWorld::GetInstance()->RayTest(rayTop, rayBottom, floorPosition)) {
		return false;
	}
	if (fabsf(floorPosition.y - m_position.y) > ATTACK_FLOOR_HEIGHT_LIMIT) {
		return false;
	}
	Vector3 pathStart = m_position;
	pathStart.y += ATTACK_PATH_HEIGHT;
	Vector3 pathEnd = floorPosition;
	pathEnd.y += ATTACK_PATH_HEIGHT;
	Vector3 toEnd = pathEnd - pathStart;
	float length = toEnd.Length();
	if (length < 1.0f) {
		return true;
	}
	toEnd.Normalize();
	return !IsSightBlocked(pathStart, pathEnd + toEnd * CAPSULE_RADIUS);
}

void Soldier::ChangeState(EnState state)
{
	if (m_state == state) {
		return;
	}
	m_state = state;
	m_reactionTimer = 0.0f;
	if (state == enState_Patrol) {
		m_suspicion = 0.0f;
	}
	m_alertTimer = 0.0f;
	m_lostTimer = 0.0f;
	m_waitTimer = 0.0f;
	if (state != enState_Attack) {
		StopBurst(0.0f);
	}
	if (state == enState_Attack) {
		SoundList::PlayAt(SoundId::EnemyAlert, ALERT_VOLUME, m_position, ALERT_SOUND_RANGE);
		m_shotTimer = FIRST_SHOT_DELAY * m_jitter * (m_hasEngaged ? REENGAGE_REACTION_RATE : 1.0f);
		m_hasEngaged = true;
		m_isAttackMoving = false;
		m_attackTimer = ATTACK_FIRST_HOLD_TIME * m_jitter;
		AlertNeighbors();
		m_coverPhase = enCoverPhase_None;
		m_coverSearchTimer = 0.0f;
	}
	else {
		m_coverPhase = enCoverPhase_None;
	}
	if (state != enState_Patrol) {
		m_markTimer = MARK_POP_TIME;
	}
}

Vector3 Soldier::GetEyePosition() const
{
	Vector3 eye = m_position;
	bool isCrouched = m_personality == enPersonality_Ambusher
		|| (m_personality == enPersonality_Cautious && m_coverPhase == enCoverPhase_Hide);
	eye.y += isCrouched ? CROUCH_EYE_HEIGHT : EYE_HEIGHT;
	return eye;
}

Vector3 Soldier::GetPlayerAimPosition() const
{
	Vector3 aim = m_player->GetPosition();
	aim.y += m_player->IsUnderground() ? DIVING_AIM_HEIGHT : PLAYER_AIM_HEIGHT;
	return aim;
}

bool Soldier::CanSeePlayer()
{
	if (m_player == nullptr || m_player->IsDead() || m_player->IsUnderground()) {
		return false;
	}

	Vector3 eye = GetEyePosition();
	Vector3 toPlayer = GetPlayerAimPosition() - eye;
	float distance = toPlayer.Length();
	if (distance > SIGHT_RANGE || distance < 0.01f) {
		return false;
	}

	if (m_state != enState_Attack) {
		Vector3 flat = toPlayer;
		flat.y = 0.0f;
		flat.Normalize();
		if (flat.Dot(GetForward()) < cosf(Math::DegToRad(SIGHT_HALF_ANGLE))) {
			return false;
		}
	}

	Vector3 direction = toPlayer;
	direction.Normalize();
	Vector3 rayStart = eye + direction * (CAPSULE_RADIUS + SIGHT_RAY_START_MARGIN);
	Vector3 rayEnd = eye + direction * (distance - SIGHT_RAY_MARGIN);
	return !IsSightBlocked(rayStart, rayEnd);
}

bool Soldier::IsSightBlocked(const Vector3& start, const Vector3& end) const
{
	Vector3 direction = end - start;
	direction.Normalize();
	Vector3 rayStart = start;
	for (int i = 0; i < SIGHT_RAY_RETRY_NUM; i++) {
		Vector3 hitPos;
		if (!PhysicsWorld::GetInstance()->RayTest(rayStart, end, hitPos)) {
			return false;
		}
		bool isCharacter = false;
		QueryGOs<EnemyBase>(ObjectName::ENEMY, [&](EnemyBase* enemy) {
			float rate = 0.0f;
			if (enemy->HitTest(hitPos, hitPos, SIGHT_CHARACTER_MARGIN, rate)) {
				isCharacter = true;
				return false;
			}
			return true;
		});
		if (!isCharacter) {
			return true;
		}
		rayStart = hitPos + direction * SIGHT_CHARACTER_SKIP;
		if ((end - rayStart).Dot(direction) <= 0.0f) {
			return false;
		}
	}
	return true;
}

bool Soldier::CanSensePlayer() const
{
	if (m_player == nullptr || m_player->IsDead() || !m_player->IsUnderground()) {
		return false;
	}
	Vector3 toPlayer = m_player->GetPosition() - m_position;
	toPlayer.y = 0.0f;
	float distance = toPlayer.Length();
	if (distance > SENSE_RANGE) {
		return false;
	}
	if (m_state == enState_Attack || distance < 0.01f) {
		return true;
	}
	toPlayer.Normalize();
	return toPlayer.Dot(GetForward()) >= cosf(Math::DegToRad(SENSE_HALF_ANGLE));
}

void Soldier::ApproachLookingAround(const Vector3& target, float deltaTime)
{
	Vector3 toTarget = target - m_position;
	toTarget.y = 0.0f;
	m_lookPhase += APPROACH_LOOK_SPEED * deltaTime;
	TurnToYaw(MathUtil::YawFromDirection(toTarget) + sinf(m_lookPhase) * APPROACH_LOOK_ANGLE, deltaTime);
	if (toTarget.Length() > APPROACH_STOP_DISTANCE) {
		Vector3 forward = GetForward();
		m_moveSpeed.x = forward.x * APPROACH_SPEED;
		m_moveSpeed.z = forward.z * APPROACH_SPEED;
	}
}

bool Soldier::MoveTo(const Vector3& target, float speed)
{
	Vector3 toTarget = target - m_position;
	toTarget.y = 0.0f;
	if (toTarget.Length() <= ARRIVE_DISTANCE) {
		return true;
	}
	toTarget.Normalize();
	Vector3 forward = GetForward();
	float facing = forward.Dot(toTarget);
	if (facing < 0.0f) {
		facing = 0.0f;
	}
	m_moveSpeed.x = forward.x * speed * facing;
	m_moveSpeed.z = forward.z * speed * facing;
	return false;
}

void Soldier::TurnTo(const Vector3& target, float deltaTime)
{
	Vector3 toTarget = target - m_position;
	toTarget.y = 0.0f;
	if (toTarget.LengthSq() < 1.0f) {
		return;
	}
	TurnToYaw(MathUtil::YawFromDirection(toTarget), deltaTime);
}

void Soldier::TurnToYaw(float targetYaw, float deltaTime)
{
	float diff = AngleDiff(m_yaw, targetYaw);
	float maxSpeed = (m_state == enState_Attack ? COMBAT_TURN_SPEED : TURN_SPEED) * m_jitter;
	float step = MathUtil::Clamp(fabsf(diff) * TURN_EASE, TURN_MIN_SPEED, maxSpeed) * deltaTime;
	if (fabsf(diff) <= step) {
		m_yaw = targetYaw;
	}
	else {
		m_yaw += diff > 0.0f ? step : -step;
	}
}

void Soldier::Shoot()
{
	float yawRad = Math::DegToRad(m_yaw);
	Vector3 forward = { sinf(yawRad), 0.0f, cosf(yawRad) };
	Vector3 right = { cosf(yawRad), 0.0f, -sinf(yawRad) };
	Vector3 muzzle = m_position + forward * MUZZLE_FORWARD + right * MUZZLE_RIGHT;
	muzzle.y += MUZZLE_HEIGHT;
	if (m_isCrouching) {
		muzzle.y += CROUCH_MUZZLE_HEIGHT - MUZZLE_HEIGHT;
	}
	if (m_muzzleBoneId >= 0) {
		muzzle = GetBonePosition(m_muzzleBoneId);
	}

	Vector3 aim = GetPlayerAimPosition();
	if (m_player->IsUnderground()) {
		aim = m_lastKnownPosition;
		aim.y += DIVING_AIM_HEIGHT;
	}
	if (m_missBurst) {
		Vector3 toAim = aim - muzzle;
		toAim.y = 0.0f;
		toAim.Normalize();
		Vector3 side = { toAim.z, 0.0f, -toAim.x };
		float sign = Random01() < 0.5f ? -1.0f : 1.0f;
		aim += side * (sign * (MISS_OFFSET_MIN + Random01() * MISS_OFFSET_RANGE));
		aim.y -= Random01() * PLAYER_AIM_HEIGHT * 0.6f;
		if (m_burstLeft <= 1) {
			m_missBurst = false;
		}
	}
	Vector3 direction = aim - muzzle;
	direction.Normalize();
	bool isMoving = m_moveSpeed.x * m_moveSpeed.x + m_moveSpeed.z * m_moveSpeed.z > WALK_ANIMATION_THRESHOLD * WALK_ANIMATION_THRESHOLD;
	float spread = isMoving ? MOVING_SHOT_SPREAD : SHOT_SPREAD;
	direction.x += RandomRange(spread);
	direction.y += RandomRange(spread);
	direction.z += RandomRange(spread);
	direction.Normalize();

	if (!isMoving && !m_isCrouching) {
		m_model.PlayAnimation(enAnimationClip_Shoot, SHOOT_BLEND_TIME);
		m_model.SetAnimationSpeed(1.0f);
		m_currentAnimation = enAnimationClip_Shoot;
		m_isShooting = true;
	}

	EnemyBullet* bullet = NewGO<EnemyBullet>(0, ObjectName::ENEMY_BULLET);
	int damage = m_type == enType_Shield ? SHIELD_SHOT_DAMAGE : (m_type == enType_Captain ? CAPTAIN_SHOT_DAMAGE : SHOT_DAMAGE);
	bullet->Init(muzzle, direction, damage);
	EffectManager* effect = EffectManager::Get();
	if (effect != nullptr) {
		effect->PlayMuzzleFlash(muzzle, direction, ENEMY_FLASH_SCALE);
	}
	SoundList::PlayAt(SoundId::EnemyShot, SHOT_VOLUME, muzzle, SHOT_SOUND_RANGE);
}

void Soldier::OnDamage()
{
	if (m_player == nullptr) {
		return;
	}
	m_lastKnownPosition = m_player->GetPosition();
	if (m_personality == enPersonality_Cautious && m_coverPhase != enCoverPhase_None && m_coverPhase != enCoverPhase_Move) {
		m_coverPhase = enCoverPhase_None;
		m_coverSearchTimer = 0.0f;
	}
	if (!m_isSteady && m_staggerImmuneTimer <= 0.0f) {
		m_staggerTimer = STAGGER_TIME;
		m_staggerImmuneTimer = STAGGER_TIME + STAGGER_IMMUNE_TIME;
		m_currentAnimation = enAnimationClip_Num;
		m_flinch = m_type == enType_Shield ? 1.0f : 0.0f;
		StopBurst(STAGGER_SHOT_DELAY);
		m_isAttackMoving = false;
	}
	if (m_state == enState_Patrol) {
		ChangeState(enState_Alert);
	}
}

void Soldier::UpdateBurst(float deltaTime, bool canFire)
{
	m_shotTimer -= deltaTime;
	if (m_shotTimer > 0.0f || !canFire) {
		return;
	}
	if (m_type == enType_Captain) {
		if (m_rocketState == enRocketState_Ready) {
			StartRocketAim();
		}
		return;
	}
	if (m_burstLeft <= 0) {
		m_burstLeft = BURST_MIN + rand() % (BURST_RANGE + 1);
		if (m_type == enType_Shield) {
			m_burstLeft = 1 + rand() % 2;
		}
	}
	Shoot();
	m_burstLeft--;
	if (m_burstLeft > 0) {
		m_shotTimer = BURST_SHOT_INTERVAL * m_jitter;
		return;
	}
	m_shotTimer = (GetTypeParam(m_type).shotInterval * BURST_PAUSE_RATE + Random01() * BURST_PAUSE_RANDOM) * m_jitter;
}

void Soldier::StopBurst(float delay)
{
	m_burstLeft = 0;
	if (m_shotTimer < delay) {
		m_shotTimer = delay;
	}
}

void Soldier::AlertNeighbors()
{
	Vector3 position = m_lastKnownPosition;
	QueryGOs<EnemyBase>(ObjectName::ENEMY, [&](EnemyBase* enemy) {
		Soldier* soldier = dynamic_cast<Soldier*>(enemy);
		if (soldier == nullptr || soldier == this || soldier->IsDead()) {
			return true;
		}
		Vector3 diff = soldier->m_position - m_position;
		if (diff.Length() <= NEIGHBOR_ALERT_RANGE) {
			soldier->ReceiveAlert(position);
		}
		return true;
	});
}

void Soldier::ReceiveAlert(const Vector3& position)
{
	if (m_state != enState_Patrol || m_pendingAlertTimer >= 0.0f) {
		return;
	}
	m_pendingAlertPosition = position;
	m_pendingAlertTimer = NEIGHBOR_ALERT_DELAY_MIN + Random01() * NEIGHBOR_ALERT_DELAY_RANGE;
}

void Soldier::UpdatePendingAlert(float deltaTime)
{
	if (m_pendingAlertTimer < 0.0f) {
		return;
	}
	m_pendingAlertTimer -= deltaTime;
	if (m_pendingAlertTimer > 0.0f) {
		return;
	}
	m_pendingAlertTimer = -1.0f;
	if (m_state == enState_Patrol) {
		m_lastKnownPosition = m_pendingAlertPosition;
		ChangeState(enState_Alert);
	}
}

void Soldier::OnDead()
{
	m_isMarkVisible = false;
	m_coverPhase = enCoverPhase_None;
	StopBurst(0.0f);
	m_rocketState = enRocketState_Ready;
	m_isAimGlowVisible = false;
	if (m_aimLight != nullptr) {
		m_aimLight->SetColor(Vector3::Zero);
		m_aimLight->Update();
	}
	if (m_type == enType_Shield) {
		float yawRad = Math::DegToRad(m_yaw);
		Vector3 forward = { sinf(yawRad), 0.0f, cosf(yawRad) };
		Vector3 position = m_position + forward * SHIELD_DROP_FORWARD;
		position.y += SHIELD_DROP_HEIGHT;
		Quaternion flat;
		flat.SetRotationDegX(90.0f);
		Quaternion yaw;
		yaw.SetRotationDegY(m_yaw);
		Quaternion rotation;
		rotation.Multiply(flat, yaw);
		m_shield.SetPosition(position);
		m_shield.SetRotation(rotation);
		m_shield.Update();
	}
	m_isShooting = false;
	m_model.SetAnimationSpeed(1.0f);
	m_model.PlayAnimation(enAnimationClip_Death, DEATH_BLEND_TIME);
	m_currentAnimation = enAnimationClip_Death;
}

void Soldier::UpdateMark(float deltaTime)
{
	m_isMarkVisible = false;
	if (m_state == enState_Patrol) {
		return;
	}

	Vector3 worldPos = m_position;
	worldPos.y += MARK_HEIGHT;
	Vector3 toMark = worldPos - g_camera3D->GetPosition();
	if (toMark.Dot(g_camera3D->GetForward()) <= 0.0f) {
		return;
	}

	if (m_markTimer > 0.0f) {
		m_markTimer -= deltaTime;
	}
	float pop = m_markTimer > 0.0f ? m_markTimer / MARK_POP_TIME : 0.0f;
	float scale = MARK_SCALE * (1.0f + pop * 0.6f);

	Vector2 screen;
	g_camera3D->CalcScreenPositionFromWorldPosition(screen, worldPos);
	m_mark.SetText(m_state == enState_Attack ? L"!" : L"?");
	float blend = m_suspicion / SUSPICION_TIME * MARK_SUSPICION_BLEND;
	Vector4 alertColor = {
		Math::Lerp(blend, MARK_ALERT_COLOR.x, MARK_ATTACK_COLOR.x),
		Math::Lerp(blend, MARK_ALERT_COLOR.y, MARK_ATTACK_COLOR.y),
		Math::Lerp(blend, MARK_ALERT_COLOR.z, MARK_ATTACK_COLOR.z),
		1.0f,
	};
	float alpha = 1.0f - GetSwitchDarkness();
	Vector4 color = m_state == enState_Attack ? MARK_ATTACK_COLOR : alertColor;
	color.w *= alpha;
	Vector4 shadowColor = MARK_SHADOW_COLOR;
	shadowColor.w *= alpha;
	m_mark.SetColor(color);
	m_mark.SetShadowParam(true, 2.0f, shadowColor);
	m_mark.SetScale(scale);
	m_mark.SetPosition({ screen.x - MARK_HALF_WIDTH * scale, screen.y + 20.0f * scale, 0.0f });
	m_isMarkVisible = true;
}

void Soldier::UpdatePaused()
{
	UpdateMark(0.0f);
}

void Soldier::Render(RenderContext& rc)
{
	EnemyBase::Render(rc);
	if (m_type == enType_Shield) {
		m_shield.Draw(rc);
	}
	if (m_isAimGlowVisible && !IsDead()) {
		m_aimGlow.Draw(rc);
	}
	if (m_isMarkVisible && !IsDead()) {
		m_mark.Draw(rc);
	}
}

bool Soldier::HitTestGuard(const Vector3& start, const Vector3& end, float radius, float& hitRate) const
{
	if (m_type != enType_Shield) {
		return false;
	}
	float yawRad = Math::DegToRad(m_yaw);
	Vector3 axisZ = { sinf(yawRad), 0.0f, cosf(yawRad) };
	Vector3 axisX = { cosf(yawRad), 0.0f, -sinf(yawRad) };
	Vector3 center = m_shieldPosition + axisZ * SHIELD_BOX_CENTER_Z;
	center.y += SHIELD_BOX_HALF.y;
	Vector3 half = SHIELD_BOX_HALF;
	half.x += radius;
	half.y += radius;
	half.z += radius;
	return HitUtil::SegmentBox(start, end, center, axisX, Vector3::AxisY, axisZ, half, hitRate);
}

void Soldier::OnGuardHit()
{
	m_isShieldHit = true;
}

void Soldier::InitShield()
{
	m_shield.Init(SHIELD_MODEL_PATH);
	UpdateShield();
}

void Soldier::UpdateShield()
{
	if (m_type != enType_Shield || IsDead()) {
		return;
	}
	float yawRad = Math::DegToRad(m_yaw);
	Vector3 forward = { sinf(yawRad), 0.0f, cosf(yawRad) };
	Vector3 right = { cosf(yawRad), 0.0f, -sinf(yawRad) };
	Vector3 position = m_position + forward * SHIELD_FORWARD + right * SHIELD_SIDE;
	position.y += SHIELD_HEIGHT;
	if (m_shieldMountBoneId >= 0) {
		position = GetBonePosition(m_shieldMountBoneId);
	}
	m_shieldPosition = position;
	Quaternion rotation;
	rotation.SetRotationDegY(m_yaw);
	m_shield.SetPosition(position);
	m_shield.SetRotation(rotation);
	m_shield.Update();
}

Vector3 Soldier::GetBonePosition(int boneId) const
{
	const Matrix& world = m_model.GetBone(boneId)->GetWorldMatrix();
	return { world.m[3][0], world.m[3][1], world.m[3][2] };
}

void Soldier::UpdateLean(float deltaTime)
{
	bool isLeaning = m_coverPhase == enCoverPhase_LeanOut || m_coverPhase == enCoverPhase_LeanShoot;
	m_lean = MathUtil::Damp(m_lean, isLeaning ? 1.0f : 0.0f, LEAN_BLEND_SPEED, deltaTime);
	m_flinch = MathUtil::Damp(m_flinch, 0.0f, FLINCH_RECOVER_SPEED, deltaTime);
	m_rotation.SetRotationDegY(m_yaw);
	float yawRad = Math::DegToRad(m_yaw);
	if (m_flinch > 0.001f) {
		Vector3 right = { cosf(yawRad), 0.0f, -sinf(yawRad) };
		Quaternion pitch;
		pitch.SetRotation(right, Math::DegToRad(-FLINCH_ANGLE * m_flinch));
		m_rotation.Multiply(pitch);
	}
}

void Soldier::InitLeanBones(Bone* bone)
{
	m_leanBones.push_back(bone);
	for (Bone* child : bone->GetChildren()) {
		InitLeanBones(child);
	}
}

void Soldier::ApplyUpperLean()
{
	if (m_lean < 0.001f || m_leanPivotBoneId < 0) {
		return;
	}
	const Matrix& pivotMatrix = m_model.GetBone(m_leanPivotBoneId)->GetLocalMatrix();
	Vector3 pivot = { pivotMatrix.m[3][0], pivotMatrix.m[3][1], pivotMatrix.m[3][2] };
	Matrix toPivot;
	toPivot.MakeTranslation(pivot * -1.0f);
	Matrix roll;
	roll.MakeRotationAxis(Vector3::AxisZ, Math::DegToRad(-LEAN_ANGLE * m_leanSide * m_lean));
	Matrix back;
	back.MakeTranslation(pivot);
	Matrix lean = toPivot * roll * back;
	for (Bone* bone : m_leanBones) {
		bone->SetLocalMatrix(bone->GetLocalMatrix() * lean);
	}
}

bool Soldier::StepTo(const Vector3& target, float speed)
{
	Vector3 toTarget = target - m_position;
	toTarget.y = 0.0f;
	float distance = toTarget.Length();
	if (distance <= STEP_ARRIVE_DISTANCE) {
		return true;
	}
	float deltaTime = g_gameTime->GetFrameDeltaTime();
	if (deltaTime > 0.0f && speed * deltaTime > distance) {
		speed = distance / deltaTime;
	}
	toTarget.Normalize();
	m_moveSpeed.x = toTarget.x * speed;
	m_moveSpeed.z = toTarget.z * speed;
	return false;
}

bool Soldier::FindFloor(const Vector3& position, Vector3& floorPosition) const
{
	Vector3 rayTop = position;
	rayTop.y = m_position.y + ATTACK_FLOOR_RAY_UP;
	Vector3 rayBottom = position;
	rayBottom.y = m_position.y - ATTACK_FLOOR_RAY_DOWN;
	if (!PhysicsWorld::GetInstance()->RayTest(rayTop, rayBottom, floorPosition)) {
		return false;
	}
	return fabsf(floorPosition.y - m_position.y) <= ATTACK_FLOOR_HEIGHT_LIMIT;
}

bool Soldier::FindCover()
{
	Vector3 target = m_lastKnownPosition;
	target.y += PLAYER_AIM_HEIGHT;
	float bestDistance = FLT_MAX;
	bool isFound = false;
	for (float radius : COVER_RADII) {
		for (int i = 0; i < COVER_DIRECTION_NUM; i++) {
			float angle = Math::PI2 * i / COVER_DIRECTION_NUM;
			Vector3 candidate = m_position + Vector3(cosf(angle), 0.0f, sinf(angle)) * radius;
			Vector3 floor;
			if (!IsReachable(candidate, floor)) {
				continue;
			}
			Vector3 toPlayer = m_lastKnownPosition - floor;
			toPlayer.y = 0.0f;
			if (toPlayer.Length() < COVER_MIN_PLAYER_DISTANCE) {
				continue;
			}
			toPlayer.Normalize();
			Vector3 eye = floor;
			eye.y += EYE_HEIGHT;
			Vector3 toTarget = target - eye;
			toTarget.Normalize();
			Vector3 sightEnd = target - toTarget * SIGHT_RAY_MARGIN;
			if (!IsSightBlocked(eye + toTarget * CAPSULE_RADIUS, sightEnd)) {
				continue;
			}
			Vector3 side = { toPlayer.z, 0.0f, -toPlayer.x };
			for (float sign = -1.0f; sign <= 1.0f; sign += 2.0f) {
				Vector3 peekFloor;
				if (!FindFloor(floor + side * (LEAN_STEP * sign), peekFloor)) {
					continue;
				}
				Vector3 stepStart = floor;
				stepStart.y += ATTACK_PATH_HEIGHT;
				Vector3 stepEnd = peekFloor;
				stepEnd.y += ATTACK_PATH_HEIGHT;
				if (IsSightBlocked(stepStart, stepEnd + side * (CAPSULE_RADIUS * sign))) {
					continue;
				}
				Vector3 peekEye = peekFloor;
				peekEye.y += EYE_HEIGHT;
				Vector3 peekToTarget = target - peekEye;
				peekToTarget.Normalize();
				if (IsSightBlocked(peekEye + peekToTarget * CAPSULE_RADIUS, target - peekToTarget * SIGHT_RAY_MARGIN)) {
					continue;
				}
				float distance = (floor - m_position).Length();
				if (distance < bestDistance) {
					bestDistance = distance;
					m_coverPosition = floor;
					m_peekPosition = peekFloor;
					m_leanSide = sign;
					isFound = true;
				}
			}
		}
	}
	return isFound;
}

void Soldier::UpdateCoverAttack(float deltaTime, bool isTracking)
{
	bool isCautious = m_personality == enPersonality_Cautious;
	bool isCaptain = m_type == enType_Captain;
	m_coverSearchTimer -= deltaTime;
	switch (m_coverPhase) {
	case enCoverPhase_None:
		if (m_coverSearchTimer <= 0.0f && !m_isShooting && m_rocketState != enRocketState_Aiming) {
			m_coverSearchTimer = COVER_SEARCH_INTERVAL;
			if (FindCover()) {
				m_coverPhase = enCoverPhase_Move;
				m_coverTimer = COVER_MOVE_TIMEOUT;
				m_isAttackMoving = false;
				StopBurst(0.0f);
				break;
			}
		}
		if (isCautious) {
			UpdateAmbushAttack(deltaTime, isTracking);
		}
		else {
			UpdateAttackStrafe(deltaTime, isTracking);
		}
		break;
	case enCoverPhase_Move:
		m_coverTimer -= deltaTime;
		if (MoveTo(m_coverPosition, RUSH_SPEED * m_jitter) || m_coverTimer <= 0.0f) {
			m_coverPhase = enCoverPhase_Hide;
			m_coverTimer = (COVER_HIDE_TIME_MIN + Random01() * COVER_HIDE_TIME_RANGE) * (isCautious ? 1.5f : 1.0f);
		}
		else {
			TurnTo(m_coverPosition, deltaTime);
		}
		break;
	case enCoverPhase_Hide:
		m_isCrouching = isCautious;
		TurnTo(m_lastKnownPosition, deltaTime);
		if (CanSeePlayer() && !(isCaptain && m_rocketState == enRocketState_Reloading)) {
			m_coverPhase = enCoverPhase_None;
			m_coverSearchTimer = COVER_RETRY_DELAY;
			m_attackTimer = 0.0f;
			break;
		}
		m_coverTimer -= deltaTime;
		if (m_coverTimer <= 0.0f && (!isCaptain || m_rocketState == enRocketState_Ready)) {
			m_coverPhase = enCoverPhase_LeanOut;
		}
		break;
	case enCoverPhase_LeanOut:
		TurnTo(m_lastKnownPosition, deltaTime);
		if (StepTo(m_peekPosition, LEAN_SPEED)) {
			m_coverPhase = enCoverPhase_LeanShoot;
			m_leanShots = LEAN_SHOTS_MIN + rand() % LEAN_SHOTS_RANGE;
			m_shotTimer = LEAN_FIRST_SHOT_DELAY;
			m_coverTimer = LEAN_SHOOT_TIMEOUT;
		}
		break;
	case enCoverPhase_LeanShoot: {
		TurnTo(m_lastKnownPosition, deltaTime);
		m_coverTimer -= deltaTime;
		m_shotTimer -= deltaTime;
		float targetYaw = MathUtil::YawFromDirection(m_lastKnownPosition - m_position);
		if (isCaptain) {
			if (m_rocketState == enRocketState_Ready && m_shotTimer <= 0.0f && fabsf(AngleDiff(m_yaw, targetYaw)) <= SHOT_FACING_ANGLE && CanSeePlayer()) {
				StartRocketAim();
			}
			if (m_rocketState == enRocketState_Reloading || (m_rocketState == enRocketState_Ready && m_coverTimer <= 0.0f)) {
				m_coverPhase = enCoverPhase_LeanBack;
			}
			break;
		}
		if (m_shotTimer <= 0.0f && fabsf(AngleDiff(m_yaw, targetYaw)) <= SHOT_FACING_ANGLE && CanSeePlayer()) {
			Shoot();
			m_leanShots--;
			m_shotTimer = LEAN_SHOT_INTERVAL;
		}
		if (m_leanShots <= 0 || m_coverTimer <= 0.0f) {
			m_coverPhase = enCoverPhase_LeanBack;
		}
		break;
	}
	case enCoverPhase_LeanBack:
		TurnTo(m_lastKnownPosition, deltaTime);
		if (StepTo(m_coverPosition, LEAN_SPEED)) {
			m_coverPhase = enCoverPhase_Hide;
			m_coverTimer = COVER_HIDE_TIME_MIN + Random01() * COVER_HIDE_TIME_RANGE;
		}
		break;
	}
}

void Soldier::UpdateRocket(float deltaTime)
{
	if (m_type != enType_Captain) {
		return;
	}
	float glow = 0.0f;
	float rate = 0.0f;
	switch (m_rocketState) {
	case enRocketState_Aiming: {
		if (m_state != enState_Attack) {
			m_rocketState = enRocketState_Ready;
			break;
		}
		m_moveSpeed.x = 0.0f;
		m_moveSpeed.z = 0.0f;
		m_rocketTimer -= deltaTime;
		rate = 1.0f - MathUtil::Clamp01(m_rocketTimer / ROCKET_AIM_TIME);
		m_aimBlinkPhase += (AIM_BLINK_START + (AIM_BLINK_END - AIM_BLINK_START) * rate) * deltaTime * Math::PI2;
		float pulse = 1.0f - AIM_LIGHT_PULSE + AIM_LIGHT_PULSE * sinf(m_aimBlinkPhase);
		glow = (AIM_LIGHT_MIN + (1.0f - AIM_LIGHT_MIN) * rate) * pulse;
		if (m_rocketTimer <= 0.0f) {
			FireRocket();
			glow = 0.0f;
		}
		break;
	}
	case enRocketState_Reloading:
		m_rocketTimer -= deltaTime;
		if (m_rocketTimer <= 0.0f) {
			m_rocketState = enRocketState_Ready;
		}
		break;
	default:
		break;
	}
	if (m_aimLight != nullptr) {
		if (m_muzzleBoneId >= 0) {
			m_aimLight->SetPosition(GetBonePosition(m_muzzleBoneId));
		}
		m_aimLight->SetColor(AIM_LIGHT_COLOR * glow);
		m_aimLight->Update();
	}
	UpdateAimGlow(glow, rate);
	HideLoadedRocket();
}

void Soldier::UpdateAimGlow(float glow, float rate)
{
	m_isAimGlowVisible = glow > 0.0f && m_muzzleBoneId >= 0;
	if (!m_isAimGlowVisible) {
		return;
	}
	Vector3 muzzle = GetBonePosition(m_muzzleBoneId);
	Vector3 toCamera = g_camera3D->GetPosition() - muzzle;
	float distance = toCamera.Length();
	toCamera.Normalize();
	Quaternion face;
	if (toCamera.Dot(Vector3::AxisZ) < FX_OPPOSITE_DOT) {
		face.SetRotationDegY(180.0f);
	}
	else {
		face.SetRotation(Vector3::AxisZ, toCamera);
	}
	float size = AIM_GLOW_SIZE_MIN + (AIM_GLOW_SIZE_MAX - AIM_GLOW_SIZE_MIN) * rate;
	size = max(size, distance * AIM_GLOW_SCREEN_RATE) / FX_PLATE_SIZE;
	bool isLast = m_rocketTimer <= AIM_GLOW_LAST_TIME;
	Vector3 color = isLast ? AIM_GLOW_LAST_COLOR : AIM_GLOW_COLOR;
	m_aimGlowColor = { color.x, color.y, color.z, isLast ? 1.0f : MathUtil::Clamp01(glow) };
	m_aimGlow.SetPosition(muzzle + toCamera * AIM_GLOW_FORWARD);
	m_aimGlow.SetRotation(face);
	m_aimGlow.SetScale({ size, size, size });
	m_aimGlow.Update();
}
void Soldier::StartRocketAim()
{
	m_rocketState = enRocketState_Aiming;
	m_rocketTimer = ROCKET_AIM_TIME;
	m_aimBlinkPhase = 0.0f;
	SoundList::PlayAt(SoundId::EnemyAlert, ALERT_VOLUME, m_position, ALERT_SOUND_RANGE);
}

void Soldier::FireRocket()
{
	m_rocketState = enRocketState_Reloading;
	m_rocketTimer = ROCKET_RELOAD_TIME;

	float yawRad = Math::DegToRad(m_yaw);
	Vector3 forward = { sinf(yawRad), 0.0f, cosf(yawRad) };
	Vector3 muzzle = m_position + forward * MUZZLE_FORWARD;
	muzzle.y += MUZZLE_HEIGHT;
	if (m_muzzleBoneId >= 0) {
		muzzle = GetBonePosition(m_muzzleBoneId);
	}
	Vector3 aim = m_lastKnownPosition;
	if (m_player != nullptr && !m_player->IsUnderground()) {
		aim = GetPlayerAimPosition();
		aim.y -= ROCKET_AIM_DROP;
	}
	else {
		aim.y += DIVING_AIM_HEIGHT;
	}
	Vector3 direction = aim - muzzle;
	direction.Normalize();
	direction.x += RandomRange(ROCKET_SPREAD);
	direction.y += RandomRange(ROCKET_SPREAD);
	direction.z += RandomRange(ROCKET_SPREAD);
	direction.Normalize();

	m_model.PlayAnimation(enAnimationClip_Shoot, SHOOT_BLEND_TIME);
	m_model.SetAnimationSpeed(1.0f);
	m_currentAnimation = enAnimationClip_Shoot;
	m_isShooting = true;

	Rocket* rocket = NewGO<Rocket>(0, ObjectName::ROCKET);
	rocket->Init(muzzle + direction * ROCKET_SPAWN_FORWARD, direction, ROCKET_DAMAGE);
	EffectManager* effect = EffectManager::Get();
	if (effect != nullptr) {
		effect->PlayMuzzleFlash(muzzle, direction, ROCKET_FLASH_SCALE);
		effect->PlayMuzzleFlash(muzzle - direction * ROCKET_BACKBLAST_BACK, direction * -1.0f, ROCKET_BACKBLAST_SCALE);
	}
	SoundList::PlayAt(SoundId::EnemyShot, ROCKET_SHOT_VOLUME, muzzle, SHOT_SOUND_RANGE);
}

void Soldier::HideLoadedRocket()
{
	if (m_rocketBoneId < 0 || m_rocketState != enRocketState_Reloading) {
		return;
	}
	Bone* bone = m_model.GetBone(m_rocketBoneId);
	Matrix scale;
	scale.MakeScaling({ ROCKET_HIDE_SCALE, ROCKET_HIDE_SCALE, ROCKET_HIDE_SCALE });
	bone->SetLocalMatrix(scale * bone->GetLocalMatrix());
}
