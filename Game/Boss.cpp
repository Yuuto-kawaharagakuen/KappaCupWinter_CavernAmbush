#include "stdafx.h"
#include "Boss.h"
#include "Player.h"
#include "EnemyBullet.h"
#include "Grenade.h"
#include "EffectManager.h"
#include "SoundList.h"
#include "MathUtil.h"
#include "HitUtil.h"
#include "ObjectNames.h"

namespace
{
	const char* const MODEL_PATH = "Assets/modelData/Boss.tkm";
	const char* const ANIMATION_PATHS[] = {
		"Assets/animData/Boss_Idle.tka",
		"Assets/animData/Boss_Shoot.tka",
		"Assets/animData/Boss_Throw.tka",
		"Assets/animData/Boss_Death.tka",
		"Assets/animData/Boss_Hit.tka",
		"Assets/animData/Boss_Walk.tka",
		"Assets/animData/Boss_StrafeL.tka",
		"Assets/animData/Boss_StrafeR.tka",
		"Assets/animData/Boss_Back.tka",
	};
	const char* const FLAME_MODEL_PATH = "Assets/modelData/MuzzleFlash.tkm";
	const char* const EMISSIVE_SHADER_PATH = "Assets/shader/Emissive.fx";
	const wchar_t* const MUZZLE_BONE = L"BossMuzzle";
	const wchar_t* const RIGHT_HAND_BONE = L"mixamorig:RightHand";
	const wchar_t* const JET_BONES[] = { L"BossJetL", L"BossJetR" };

	const float MODEL_SCALE = 1.25f;
	const Vector3 JET_FALLBACK_OFFSETS[] = { { 12.0f, 135.0f, -48.0f }, { -12.0f, 135.0f, -48.0f } };
	const Vector3 MUZZLE_FALLBACK_OFFSET = { -8.0f, 175.0f, 88.0f };
	const Vector3 HAND_FALLBACK_OFFSET = { -22.0f, 150.0f, 38.0f };

	const int MAX_HP = 500;
	const float CAPSULE_RADIUS = 44.0f;
	const float CAPSULE_HEIGHT = 150.0f;
	const float BODY_HEIGHT = 245.0f;
	const float GRAVITY = 980.0f;

	const float HOVER_HEIGHT = 280.0f;
	const float MIN_HOVER_HEIGHT = 60.0f;
	const float CEILING_MARGIN = 40.0f;
	const float BOB_HEIGHT = 18.0f;
	const float BOB_SPEED = 1.8f;
	const float HEIGHT_GAIN = 2.5f;
	const float MAX_VERTICAL_SPEED = 260.0f;
	const float FLOOR_RAY_LENGTH = 2000.0f;
	const float CEILING_RAY_LENGTH = 2000.0f;

	const float MOVE_SPEED = 240.0f;
	const float MOVE_ACCEL = 2.5f;
	const float MOVE_SLOW_DISTANCE = 200.0f;
	const float MOVE_ARRIVE_DISTANCE = 40.0f;
	const float MOVE_INTERVAL_MIN = 2.5f;
	const float MOVE_INTERVAL_RANGE = 2.0f;
	const float ORBIT_MIN = 420.0f;
	const float ORBIT_MAX = 650.0f;
	const int MOVE_TRY_NUM = 8;
	const float MOVE_PATH_HEIGHT = 100.0f;
	const float TURN_SPEED = 200.0f;

	const float ACTIVATE_RANGE = 1500.0f;
	const float SIGHT_RANGE = 2200.0f;
	const float EYE_HEIGHT = 212.0f;
	const float PLAYER_AIM_HEIGHT = 120.0f;
	const float DIVING_AIM_HEIGHT = 20.0f;
	const float SIGHT_RAY_MARGIN = 50.0f;
	const float SIGHT_CHARACTER_MARGIN = 5.0f;
	const float SIGHT_CHARACTER_SKIP = 100.0f;
	const int SIGHT_RAY_RETRY_NUM = 4;

	const float FIRST_ATTACK_DELAY = 1.2f;
	const float GROUND_FIRST_ATTACK_DELAY = 2.0f;
	const int RIFLE_BURST_MIN = 4;
	const int RIFLE_BURST_MAX = 8;
	const float RIFLE_INTERVAL = 0.22f;
	const float RIFLE_REST_TIME = 1.3f;
	const float NO_SIGHT_RETRY_TIME = 0.5f;
	const int SHOT_DAMAGE = 15;
	const float SHOT_SPREAD = 0.045f;
	const float SHOT_VOLUME = 0.6f;
	const float SHOT_SOUND_RANGE = 4000.0f;
	const float FLASH_SCALE = 1.5f;
	struct GrenadeChance
	{
		float maxDistance;
		float rate;
	};
	const GrenadeChance GRENADE_CHANCES[] = {
		{ 250.0f, 0.6f },
		{ 600.0f, 0.35f },
		{ 1000.0f, 0.2f },
		{ FLT_MAX, 0.15f },
	};
	const float GRENADE_COOLDOWN = 2.0f;
	const int GRENADE_DAMAGE = 35;
	const float THROW_ANIMATION_SPEED = 1.6f;
	const float THROW_RELEASE_TIME = 38.0f / 30.0f / THROW_ANIMATION_SPEED;
	const float THROW_TIME = 66.0f / 30.0f / THROW_ANIMATION_SPEED;
	const float GRENADE_REST_TIME = 0.5f;
	const float GRENADE_TARGET_SPREAD = 70.0f;
	const float GRENADE_FLIGHT_SPEED = 650.0f;
	const float GRENADE_FLIGHT_MIN = 0.8f;
	const float GRENADE_FLIGHT_MAX = 1.6f;

	const float HIT_ANIMATION_SPEED = 1.5f;
	const float HIT_COOLDOWN = 2.5f;
	const float ANIMATION_BLEND_TIME = 0.2f;
	const float SHOOT_BLEND_TIME = 0.05f;
	const float DEATH_BLEND_TIME = 0.1f;
	const float DEFEAT_DELAY = 3.5f;

	const float JET_EMISSION = 2.4f;
	const float JET_SCALE = 1.9f;
	const float JET_LENGTH_RATE = 1.8f;
	const float JET_FLICKER_SPEED = 30.0f;
	const float JET_FLICKER_RATE = 0.2f;
	const Vector3 JET_LIGHT_COLOR = { 5.0f, 3.0f, 1.2f };
	const float JET_LIGHT_RANGE = 550.0f;
	const float JET_LIGHT_POW = 1.5f;
	const float JET_LIGHT_DOWN = 50.0f;
	const float JET_SOUND_VOLUME = 0.6f;
	const float JET_SOUND_RANGE = 2500.0f;

	const float BREAKDOWN_HP_RATE = 0.5f;
	const float BREAKDOWN_SINK_SPEED = 40.0f;
	const float BREAKDOWN_SHAKE_YAW = 6.0f;
	const float SPUTTER_INTERVAL_MIN = 0.05f;
	const float SPUTTER_INTERVAL_RANGE = 0.18f;
	const float SPUTTER_OFF_RATE = 0.45f;
	const float SPUTTER_POP_RATE = 0.35f;
	const float JET_BLAST_TIME = 1.5f;
	const float JET_BLAST_SCALE = 0.45f;
	const float FALL_TILT_SPEED = 40.0f;
	const float FALL_TILT_MAX = 28.0f;
	const float LAND_TILT_RECOVER = 4.0f;
	const float LAND_HOLD_TIME = 2.2f;
	const float LAND_DUST_RADIUS = 70.0f;
	const int LAND_DUST_NUM = 6;
	const float BREAKDOWN_SMOKE_INTERVAL = 0.06f;
	const float GROUND_SMOKE_INTERVAL = 0.22f;

	const float GROUND_MOVE_SPEED = 150.0f;
	const float GROUND_MOVE_ACCEL = 4.0f;
	const float GROUND_ORBIT_MIN = 450.0f;
	const float GROUND_ORBIT_MAX = 800.0f;
	const float GROUND_RIFLE_REST_TIME = 0.9f;
	const float GROUND_GRENADE_RATE = 1.4f;
	const float GROUND_PROBE_STEP = 40.0f;
	const float GROUND_PROBE_UP = 150.0f;
	const float GROUND_PROBE_DOWN = 200.0f;
	const float GROUND_STEP_LIMIT = 18.0f;
	const float GROUND_HEIGHT_LIMIT = 70.0f;
	const float GROUND_AHEAD_DISTANCE = 70.0f;
	const float GROUND_AHEAD_LIMIT = 22.0f;
	const float COVER_RADII[] = { 220.0f, 400.0f, 600.0f };
	const int COVER_DIRECTION_NUM = 16;
	const float COVER_MIN_PLAYER_DISTANCE = 400.0f;
	const float COVER_MAX_PLAYER_DISTANCE = 1300.0f;
	const float COVER_CHEST_HEIGHT = 150.0f;
	const float COVER_PEEK_STEPS[] = { 110.0f, 170.0f };
	const float COVER_MOVE_SPEED = 210.0f;
	const float COVER_PEEK_SPEED = 170.0f;
	const float COVER_MOVE_TIMEOUT = 4.5f;
	const float COVER_STEP_TIMEOUT = 1.5f;
	const float COVER_HIDE_TIME_MIN = 0.8f;
	const float COVER_HIDE_TIME_RANGE = 1.0f;
	const float COVER_PEEK_SHOOT_TIMEOUT = 3.0f;
	const float COVER_PEEK_FIRST_SHOT = 0.15f;
	const int COVER_CYCLE_MAX = 3;
	const float COVER_SEARCH_INTERVAL = 1.0f;
	const float COVER_RELOCATE_DELAY = 2.5f;
	const float COVER_ARRIVE_DISTANCE = 25.0f;
	const float PLAYER_EYE_START = 40.0f;
	const float MOVE_CLIP_MIN_SPEED = 40.0f;
	const float MOVE_CLIP_FRONT_DOT = 0.5f;

	float AngleDiff(float from, float to)
	{
		return fmodf(to - from + 540.0f, 360.0f) - 180.0f;
	}

	float Random01()
	{
		return static_cast<float>(rand()) / RAND_MAX;
	}

	float RandomRange(float range)
	{
		return (Random01() * 2.0f - 1.0f) * range;
	}
}

Boss::Boss()
{
}

Boss::~Boss()
{
	SoundList::StopLoop(m_jetSound);
}

void Boss::OnStart()
{
	for (int i = 0; i < enAnimationClip_Num; i++) {
		m_animationClips[i].Load(ANIMATION_PATHS[i]);
		m_animationClips[i].SetLoopFlag(i == enAnimationClip_Idle || i >= enAnimationClip_Walk);
	}
	m_modelScale = MODEL_SCALE;
	InitBase(MODEL_PATH, MAX_HP, CAPSULE_RADIUS, CAPSULE_HEIGHT, m_animationClips, enAnimationClip_Num);
	m_player = FindGO<Player>(ObjectName::PLAYER);
	m_rotation.SetRotationDegY(m_yaw);
	m_muzzleBoneId = m_model.FindBoneID(MUZZLE_BONE);
	m_rightHandBoneId = m_model.FindBoneID(RIGHT_HAND_BONE);
	PlayClip(enAnimationClip_Idle, 1.0f, 0.0f);
	InitJets();
	m_jetSound = SoundList::PlayLoop(SoundId::BossJet, 0.0f);
}

void Boss::InitJets()
{
	m_jetEmission = JET_EMISSION;
	for (int i = 0; i < 2; i++) {
		Jet& jet = m_jets[i];
		ModelInitData initData;
		initData.m_tkmFilePath = FLAME_MODEL_PATH;
		initData.m_fxFilePath = EMISSIVE_SHADER_PATH;
		initData.m_vsEntryPointFunc = "VSMain";
		initData.m_psEntryPointFunc = "PSMain";
		initData.m_expandConstantBuffer = &m_jetEmission;
		initData.m_expandConstantBufferSize = sizeof(m_jetEmission);
		initData.m_alphaBlendMode = AlphaBlendMode_Add;
		initData.m_isDepthWrite = false;
		initData.m_cullMode = D3D12_CULL_MODE_NONE;
		jet.flame.Init(initData);
		jet.boneId = m_model.FindBoneID(JET_BONES[i]);
		jet.fallbackOffset = JET_FALLBACK_OFFSETS[i];
	}
	m_jetLight = std::make_unique<PointLight>();
	m_jetLight->Init();
	m_jetLight->SetColor(JET_LIGHT_COLOR);
	m_jetLight->SetRange(JET_LIGHT_RANGE);
	m_jetLight->SetAffectPowParam(JET_LIGHT_POW);
	m_jetLight->SetPosition(m_position);
	m_jetLight->Update();
}

void Boss::UpdateAlive()
{
	float deltaTime = g_gameTime->GetFrameDeltaTime();
	if (m_hitCooldown > 0.0f) {
		m_hitCooldown -= deltaTime;
	}
	if (m_grenadeCooldown > 0.0f) {
		m_grenadeCooldown -= deltaTime;
	}

	if (m_phase == enPhase_Breakdown) {
		UpdateBreakdown(deltaTime);
	}
	else if (m_phase == enPhase_Ground) {
		UpdateGroundMove(deltaTime);
		TurnToPlayer(deltaTime);
		UpdateAttack(deltaTime);
		UpdateJetSmoke(deltaTime);
	}
	else {
		UpdateHover(deltaTime);
		if (!m_isBattle) {
			UpdateWait();
			m_moveSpeed.x = 0.0f;
			m_moveSpeed.z = 0.0f;
		}
		else {
			UpdateMove(deltaTime);
			TurnToPlayer(deltaTime);
			UpdateAttack(deltaTime);
		}
	}
	Quaternion yaw;
	yaw.SetRotationDegY(m_yaw);
	if (fabsf(m_tilt) > 0.01f) {
		Quaternion tilt;
		tilt.SetRotationDegZ(m_tilt * m_tiltDirection);
		m_rotation.Multiply(tilt, yaw);
	}
	else {
		m_rotation = yaw;
	}
	UpdateAnimation();
	UpdateJets(deltaTime);
	UpdateJetSound();
}

bool Boss::CanTakeDamage(const Vector3& direction) const
{
	return m_phase != enPhase_Breakdown;
}

void Boss::StartBreakdown()
{
	m_phase = enPhase_Breakdown;
	m_breakdownTimer = 0.0f;
	m_landTimer = -1.0f;
	m_tilt = 0.0f;
	m_tiltDirection = Random01() < 0.5f ? -1.0f : 1.0f;
	m_sputterTimer = 0.0f;
	m_smokeTimer = 0.0f;
	m_horizontalSpeed = Vector3::Zero;
	m_moveSpeed = Vector3::Zero;
	m_attack = enAttack_Rest;
	m_attackTimer = 0.0f;
	m_isBattle = true;
	PlayClip(enAnimationClip_Hit, 1.0f, SHOOT_BLEND_TIME);
	m_isAnimationLocked = true;
}

void Boss::UpdateBreakdown(float deltaTime)
{
	m_breakdownTimer += deltaTime;
	m_moveSpeed.x = 0.0f;
	m_moveSpeed.z = 0.0f;
	EffectManager* effect = EffectManager::Get();

	if (m_isJetOn) {
		m_moveSpeed.y = -BREAKDOWN_SINK_SPEED;
		m_yaw += RandomRange(BREAKDOWN_SHAKE_YAW);
		m_sputterTimer -= deltaTime;
		if (m_sputterTimer <= 0.0f) {
			m_sputterTimer = SPUTTER_INTERVAL_MIN + Random01() * SPUTTER_INTERVAL_RANGE;
			m_isJetSputterOn = Random01() > SPUTTER_OFF_RATE;
			if (effect != nullptr && Random01() < SPUTTER_POP_RATE) {
				effect->PlayRocketSmoke(GetJetCenter());
				effect->PlayRocketSmoke(GetJetCenter());
			}
		}
		if (m_breakdownTimer >= JET_BLAST_TIME) {
			StopJets();
			m_isJetBlastFlag = true;
			if (effect != nullptr) {
				effect->PlayExplosion(GetJetCenter(), JET_BLAST_SCALE);
			}
			SoundList::Play(SoundId::GrenadeExplode, 0.8f);
			SoundList::Play(SoundId::EnemyDown, 1.0f, 0.5f);
		}
	}
	else if (m_landTimer < 0.0f) {
		m_moveSpeed.y -= GRAVITY * deltaTime;
		m_tilt = min(FALL_TILT_MAX, m_tilt + FALL_TILT_SPEED * deltaTime);
		bool isFloorFound = false;
		float floorY = FindFloorY(m_position, isFloorFound);
		if (m_charaCon.IsOnGround() || (isFloorFound && m_position.y <= floorY + 1.0f)) {
			m_landTimer = 0.0f;
			m_moveSpeed.y = 0.0f;
			m_isLandedFlag = true;
			PlayClip(enAnimationClip_Hit, 0.8f, SHOOT_BLEND_TIME);
			m_isAnimationLocked = true;
			SoundList::Play(SoundId::EnemyDown, 1.0f, 0.7f);
			SoundList::Play(SoundId::GrenadeExplode, 0.5f, 1.3f);
			if (effect != nullptr) {
				for (int i = 0; i < LAND_DUST_NUM; i++) {
					float angle = Math::PI2 * i / LAND_DUST_NUM;
					Vector3 position = m_position;
					position.x += sinf(angle) * LAND_DUST_RADIUS;
					position.z += cosf(angle) * LAND_DUST_RADIUS;
					effect->PlayBulletImpact(position, Vector3::Down, true);
				}
			}
		}
	}
	else {
		m_landTimer += deltaTime;
		m_moveSpeed.y = 0.0f;
		m_tilt = MathUtil::Damp(m_tilt, 0.0f, LAND_TILT_RECOVER, deltaTime);
		if (m_landTimer >= LAND_HOLD_TIME) {
			m_tilt = 0.0f;
			m_phase = enPhase_Ground;
			m_hasMoveTarget = false;
			m_moveTimer = 0.0f;
			StartRest(GROUND_FIRST_ATTACK_DELAY);
		}
	}
	m_smokeTimer -= deltaTime;
	if (m_smokeTimer <= 0.0f && effect != nullptr) {
		m_smokeTimer = BREAKDOWN_SMOKE_INTERVAL;
		effect->PlayRocketSmoke(GetJetCenter());
	}
}

void Boss::UpdateGroundMove(float deltaTime)
{
	Vector3 desired = Vector3::Zero;
	if (!UpdateGroundCover(deltaTime, desired)) {
		m_moveTimer -= deltaTime;
		if (m_moveTimer <= 0.0f || !m_hasMoveTarget) {
			m_hasMoveTarget = ChooseMoveTarget();
			m_moveTimer = MOVE_INTERVAL_MIN + Random01() * MOVE_INTERVAL_RANGE;
		}
		if (m_hasMoveTarget && m_attack == enAttack_Rest) {
			Vector3 toTarget = m_moveTarget - m_position;
			toTarget.y = 0.0f;
			float distance = toTarget.Length();
			if (distance > MOVE_ARRIVE_DISTANCE) {
				toTarget.Normalize();
				desired = toTarget * GROUND_MOVE_SPEED * MathUtil::Clamp01(distance / MOVE_SLOW_DISTANCE);
			}
			else {
				m_hasMoveTarget = false;
			}
		}
	}
	if (desired.LengthSq() > 1.0f) {
		Vector3 direction = desired;
		direction.Normalize();
		if (IsFloorAheadBlocked(direction)) {
			desired = Vector3::Zero;
			m_hasMoveTarget = false;
			if (m_coverPhase != enCoverPhase_None) {
				m_coverPhase = enCoverPhase_None;
				m_coverSearchTimer = COVER_SEARCH_INTERVAL;
			}
		}
	}
	float rate = 1.0f - expf(-GROUND_MOVE_ACCEL * deltaTime);
	m_horizontalSpeed.x += (desired.x - m_horizontalSpeed.x) * rate;
	m_horizontalSpeed.z += (desired.z - m_horizontalSpeed.z) * rate;
	m_moveSpeed.x = m_horizontalSpeed.x;
	m_moveSpeed.z = m_horizontalSpeed.z;
}

bool Boss::UpdateGroundCover(float deltaTime, Vector3& desired)
{
	m_coverSearchTimer -= deltaTime;
	bool isArrived = false;
	switch (m_coverPhase) {
	case enCoverPhase_None:
		if (m_coverSearchTimer > 0.0f || m_attack != enAttack_Rest) {
			return false;
		}
		m_coverSearchTimer = COVER_SEARCH_INTERVAL;
		if (!FindGroundCover()) {
			return false;
		}
		m_coverPhase = enCoverPhase_Move;
		m_coverTimer = COVER_MOVE_TIMEOUT;
		m_coverCycles = 0;
		return true;
	case enCoverPhase_Move:
		m_coverTimer -= deltaTime;
		desired = MoveToward(m_coverPosition, COVER_MOVE_SPEED, isArrived);
		if (isArrived || m_coverTimer <= 0.0f) {
			m_coverPhase = enCoverPhase_Hide;
			m_coverTimer = COVER_HIDE_TIME_MIN + Random01() * COVER_HIDE_TIME_RANGE;
		}
		return true;
	case enCoverPhase_Hide:
		if (m_attack == enAttack_Rest && !IsHiddenFromPlayer(m_position)) {
			m_coverPhase = enCoverPhase_None;
			m_coverSearchTimer = 0.0f;
			return true;
		}
		m_coverTimer -= deltaTime;
		if (m_coverTimer <= 0.0f && m_attack == enAttack_Rest) {
			if (m_coverCycles >= COVER_CYCLE_MAX) {
				m_coverPhase = enCoverPhase_None;
				m_coverSearchTimer = COVER_RELOCATE_DELAY;
				m_hasMoveTarget = false;
				return false;
			}
			m_coverPhase = enCoverPhase_PeekOut;
			m_coverTimer = COVER_STEP_TIMEOUT;
		}
		return true;
	case enCoverPhase_PeekOut:
		m_coverTimer -= deltaTime;
		desired = MoveToward(m_peekPosition, COVER_PEEK_SPEED, isArrived);
		if (isArrived || m_coverTimer <= 0.0f) {
			m_coverPhase = enCoverPhase_PeekShoot;
			m_coverTimer = COVER_PEEK_SHOOT_TIMEOUT;
			if (m_attack == enAttack_Rest) {
				m_attackTimer = min(m_attackTimer, COVER_PEEK_FIRST_SHOT);
			}
		}
		return true;
	case enCoverPhase_PeekShoot:
		m_coverTimer -= deltaTime;
		if (m_attack == enAttack_Rest && (m_attackTimer > COVER_PEEK_FIRST_SHOT || m_coverTimer <= 0.0f)) {
			m_coverPhase = enCoverPhase_PeekBack;
			m_coverTimer = COVER_STEP_TIMEOUT;
		}
		return true;
	case enCoverPhase_PeekBack:
		m_coverTimer -= deltaTime;
		desired = MoveToward(m_coverPosition, COVER_PEEK_SPEED, isArrived);
		if (isArrived || m_coverTimer <= 0.0f) {
			m_coverPhase = enCoverPhase_Hide;
			m_coverTimer = COVER_HIDE_TIME_MIN + Random01() * COVER_HIDE_TIME_RANGE;
			m_coverCycles++;
		}
		return true;
	}
	return false;
}

Vector3 Boss::MoveToward(const Vector3& target, float speed, bool& isArrived) const
{
	Vector3 toTarget = target - m_position;
	toTarget.y = 0.0f;
	float distance = toTarget.Length();
	isArrived = distance <= COVER_ARRIVE_DISTANCE;
	if (isArrived) {
		return Vector3::Zero;
	}
	toTarget.Normalize();
	return toTarget * speed * MathUtil::Clamp(distance / MOVE_SLOW_DISTANCE, 0.35f, 1.0f);
}

bool Boss::CanStartAttack() const
{
	return m_coverPhase != enCoverPhase_Move
		&& m_coverPhase != enCoverPhase_PeekOut
		&& m_coverPhase != enCoverPhase_PeekBack;
}

bool Boss::FindGroundCover()
{
	if (m_player == nullptr || m_player->IsDead()) {
		return false;
	}
	Vector3 playerPosition = m_player->GetPosition();
	Vector3 aim = GetPlayerAimPosition();
	float bestScore = FLT_MAX;
	bool isFound = false;
	for (float radius : COVER_RADII) {
		for (int i = 0; i < COVER_DIRECTION_NUM; i++) {
			float angle = Math::PI2 * (i + Random01() * 0.5f) / COVER_DIRECTION_NUM;
			Vector3 candidate = m_position + Vector3(cosf(angle), 0.0f, sinf(angle)) * radius;
			Vector3 toPlayer = playerPosition - candidate;
			toPlayer.y = 0.0f;
			float playerDistance = toPlayer.Length();
			if (playerDistance < COVER_MIN_PLAYER_DISTANCE || playerDistance > COVER_MAX_PLAYER_DISTANCE) {
				continue;
			}
			if (!IsHiddenFromPlayer(candidate)) {
				continue;
			}
			Vector3 floor;
			if (!IsGroundPathClear(m_position, candidate, &floor) || !IsHiddenFromPlayer(floor)) {
				continue;
			}
			toPlayer.Normalize();
			Vector3 side = { toPlayer.z, 0.0f, -toPlayer.x };
			for (float step : COVER_PEEK_STEPS) {
				for (float sign = -1.0f; sign <= 1.0f; sign += 2.0f) {
					Vector3 peekFloor;
					if (!IsGroundPathClear(floor, floor + side * (step * sign), &peekFloor)) {
						continue;
					}
					Vector3 eye = peekFloor;
					eye.y += EYE_HEIGHT;
					Vector3 toAim = aim - eye;
					toAim.Normalize();
					if (IsSightBlocked(eye, aim - toAim * SIGHT_RAY_MARGIN)) {
						continue;
					}
					float score = (floor - m_position).Length() + step;
					if (score < bestScore) {
						bestScore = score;
						m_coverPosition = floor;
						m_peekPosition = peekFloor;
						isFound = true;
					}
				}
			}
		}
		if (isFound) {
			break;
		}
	}
	return isFound;
}

bool Boss::IsHiddenFromPlayer(const Vector3& floor) const
{
	if (m_player == nullptr) {
		return false;
	}
	Vector3 chest = floor;
	chest.y += COVER_CHEST_HEIGHT;
	Vector3 eye = m_player->GetPosition();
	eye.y += Player::EYE_HEIGHT;
	Vector3 toChest = chest - eye;
	toChest.Normalize();
	return IsSightBlocked(eye + toChest * PLAYER_EYE_START, chest - toChest * CAPSULE_RADIUS);
}

bool Boss::IsGroundPathClear(const Vector3& from, const Vector3& to, Vector3* floorOut) const
{
	Vector3 delta = to - from;
	delta.y = 0.0f;
	int steps = max(1, static_cast<int>(ceilf(delta.Length() / GROUND_PROBE_STEP)));
	float previousY = from.y;
	for (int i = 1; i <= steps; i++) {
		Vector3 point = from + delta * (static_cast<float>(i) / steps);
		bool isFound = false;
		float floorY = ProbeFloorY(point, from.y, isFound);
		if (!isFound || fabsf(floorY - previousY) > GROUND_STEP_LIMIT || fabsf(floorY - from.y) > GROUND_HEIGHT_LIMIT) {
			return false;
		}
		previousY = floorY;
		if (i == steps && floorOut != nullptr) {
			*floorOut = point;
			floorOut->y = floorY;
		}
	}
	Vector3 rayStart = from;
	rayStart.y += MOVE_PATH_HEIGHT;
	Vector3 rayEnd = from + delta;
	rayEnd.y = previousY + MOVE_PATH_HEIGHT;
	Vector3 side = { delta.z, 0.0f, -delta.x };
	side.Normalize();
	for (float sign = -1.0f; sign <= 1.0f; sign += 1.0f) {
		Vector3 offset = side * (CAPSULE_RADIUS * sign);
		Vector3 hitPos;
		if (HitUtil::StaticRayTest(rayStart + offset, rayEnd + offset, hitPos)) {
			return false;
		}
	}
	return true;
}

float Boss::ProbeFloorY(const Vector3& point, float baseY, bool& isFound) const
{
	Vector3 start = point;
	start.y = baseY + GROUND_PROBE_UP;
	Vector3 end = point;
	end.y = baseY - GROUND_PROBE_DOWN;
	Vector3 hitPos;
	isFound = HitUtil::StaticRayTest(start, end, hitPos);
	return isFound ? hitPos.y : end.y;
}

bool Boss::IsFloorAheadBlocked(const Vector3& direction) const
{
	Vector3 point = m_position + direction * GROUND_AHEAD_DISTANCE;
	bool isFound = false;
	float floorY = ProbeFloorY(point, m_position.y, isFound);
	return !isFound || floorY - m_position.y > GROUND_AHEAD_LIMIT;
}

void Boss::UpdateJetSmoke(float deltaTime)
{
	m_smokeTimer -= deltaTime;
	if (m_smokeTimer > 0.0f) {
		return;
	}
	m_smokeTimer = GROUND_SMOKE_INTERVAL;
	EffectManager* effect = EffectManager::Get();
	if (effect != nullptr) {
		effect->PlayRocketSmoke(GetJetCenter());
	}
}

Boss::EnAnimationClip Boss::ChooseMoveClip() const
{
	Vector3 velocity = m_horizontalSpeed;
	velocity.y = 0.0f;
	if (velocity.Length() < MOVE_CLIP_MIN_SPEED) {
		return enAnimationClip_Idle;
	}
	velocity.Normalize();
	Vector3 forward = Vector3::AxisZ;
	Quaternion yaw;
	yaw.SetRotationDegY(m_yaw);
	yaw.Apply(forward);
	float frontDot = forward.Dot(velocity);
	if (frontDot >= MOVE_CLIP_FRONT_DOT) {
		return enAnimationClip_Walk;
	}
	if (frontDot <= -MOVE_CLIP_FRONT_DOT) {
		return enAnimationClip_Back;
	}
	Vector3 right;
	right.Cross(Vector3::Up, forward);
	return right.Dot(velocity) > 0.0f ? enAnimationClip_StrafeR : enAnimationClip_StrafeL;
}

Vector3 Boss::GetJetCenter() const
{
	return (GetBonePosition(m_jets[0].boneId, m_jets[0].fallbackOffset) + GetBonePosition(m_jets[1].boneId, m_jets[1].fallbackOffset)) * 0.5f;
}

void Boss::UpdateWait()
{
	if (m_player == nullptr || !CanSeePlayer()) {
		return;
	}
	Vector3 toPlayer = m_player->GetPosition() - m_position;
	toPlayer.y = 0.0f;
	if (toPlayer.Length() <= ACTIVATE_RANGE) {
		m_isBattle = true;
		StartRest(FIRST_ATTACK_DELAY);
	}
}

void Boss::UpdateHover(float deltaTime)
{
	m_hoverPhase += BOB_SPEED * deltaTime;
	bool isFloorFound = false;
	float floorY = FindFloorY(m_position, isFloorFound);
	if (!isFloorFound) {
		floorY = m_position.y - HOVER_HEIGHT;
	}
	float targetY = floorY + HOVER_HEIGHT + sinf(m_hoverPhase) * BOB_HEIGHT;
	bool isCeilingFound = false;
	float ceilingY = FindCeilingY(m_position, isCeilingFound);
	if (isCeilingFound) {
		targetY = min(targetY, ceilingY - BODY_HEIGHT - CEILING_MARGIN);
	}
	targetY = max(targetY, floorY + MIN_HOVER_HEIGHT);
	m_moveSpeed.y = MathUtil::Clamp((targetY - m_position.y) * HEIGHT_GAIN, -MAX_VERTICAL_SPEED, MAX_VERTICAL_SPEED);
}

void Boss::UpdateMove(float deltaTime)
{
	m_moveTimer -= deltaTime;
	if (m_moveTimer <= 0.0f || !m_hasMoveTarget) {
		m_hasMoveTarget = ChooseMoveTarget();
		m_moveTimer = MOVE_INTERVAL_MIN + Random01() * MOVE_INTERVAL_RANGE;
	}

	Vector3 desired = Vector3::Zero;
	if (m_hasMoveTarget) {
		Vector3 toTarget = m_moveTarget - m_position;
		toTarget.y = 0.0f;
		float distance = toTarget.Length();
		if (distance > MOVE_ARRIVE_DISTANCE) {
			toTarget.Normalize();
			desired = toTarget * MOVE_SPEED * MathUtil::Clamp01(distance / MOVE_SLOW_DISTANCE);
		}
	}
	float rate = 1.0f - expf(-MOVE_ACCEL * deltaTime);
	m_horizontalSpeed.x += (desired.x - m_horizontalSpeed.x) * rate;
	m_horizontalSpeed.z += (desired.z - m_horizontalSpeed.z) * rate;
	m_moveSpeed.x = m_horizontalSpeed.x;
	m_moveSpeed.z = m_horizontalSpeed.z;
}

bool Boss::ChooseMoveTarget()
{
	if (m_player == nullptr) {
		return false;
	}
	Vector3 center = m_player->GetPosition();
	bool isGround = m_phase == enPhase_Ground;
	float orbitMin = isGround ? GROUND_ORBIT_MIN : ORBIT_MIN;
	float orbitMax = isGround ? GROUND_ORBIT_MAX : ORBIT_MAX;
	float candidateY = isGround ? m_position.y + MOVE_PATH_HEIGHT : m_position.y;
	for (int i = 0; i < MOVE_TRY_NUM; i++) {
		float angle = Random01() * Math::PI2;
		float distance = orbitMin + Random01() * (orbitMax - orbitMin);
		Vector3 candidate = { center.x + sinf(angle) * distance, candidateY, center.z + cosf(angle) * distance };
		if (isGround) {
			Vector3 floor;
			if (!IsGroundPathClear(m_position, candidate, &floor)) {
				continue;
			}
			m_moveTarget = floor;
			return true;
		}
		bool isFloorFound = false;
		FindFloorY(candidate, isFloorFound);
		if (!isFloorFound) {
			continue;
		}
		Vector3 from = m_position;
		from.y += MOVE_PATH_HEIGHT;
		Vector3 to = candidate;
		to.y += MOVE_PATH_HEIGHT;
		Vector3 hitPos;
		if (PhysicsWorld::GetInstance()->RayTest(from, to, hitPos)) {
			continue;
		}
		m_moveTarget = candidate;
		return true;
	}
	return false;
}

void Boss::UpdateAttack(float deltaTime)
{
	m_attackTimer -= deltaTime;
	switch (m_attack) {
	case enAttack_Rest:
		if (m_attackTimer > 0.0f || !CanStartAttack()) {
			break;
		}
		if (ShouldThrowGrenade()) {
			m_attack = enAttack_Grenade;
			StartThrow();
		}
		else if (CanSeePlayer()) {
			m_attack = enAttack_Rifle;
			m_shotsLeft = RIFLE_BURST_MIN + rand() % (RIFLE_BURST_MAX - RIFLE_BURST_MIN + 1);
			m_attackTimer = 0.0f;
		}
		else {
			m_attackTimer = NO_SIGHT_RETRY_TIME;
		}
		break;
	case enAttack_Rifle:
		if (m_attackTimer > 0.0f) {
			break;
		}
		if (m_shotsLeft <= 0 || !CanSeePlayer()) {
			StartRest(m_phase == enPhase_Ground ? GROUND_RIFLE_REST_TIME : RIFLE_REST_TIME);
			break;
		}
		ShootRifle();
		m_shotsLeft--;
		m_attackTimer = RIFLE_INTERVAL;
		break;
	case enAttack_Grenade:
		if (!m_isGrenadeReleased && m_attackTimer <= THROW_TIME - THROW_RELEASE_TIME) {
			ReleaseGrenade();
		}
		if (m_attackTimer > 0.0f) {
			break;
		}
		StartRest(GRENADE_REST_TIME);
		break;
	}
}

void Boss::StartRest(float time)
{
	m_attack = enAttack_Rest;
	m_attackTimer = time;
}

float Boss::GetHorizontalDistanceToPlayer() const
{
	if (m_player == nullptr) {
		return FLT_MAX;
	}
	Vector3 diff = m_player->GetPosition() - m_position;
	diff.y = 0.0f;
	return diff.Length();
}

bool Boss::ShouldThrowGrenade() const
{
	if (m_grenadeCooldown > 0.0f) {
		return false;
	}
	float distance = GetHorizontalDistanceToPlayer();
	float rateScale = m_phase == enPhase_Ground ? GROUND_GRENADE_RATE : 1.0f;
	for (const GrenadeChance& chance : GRENADE_CHANCES) {
		if (distance <= chance.maxDistance) {
			return Random01() < chance.rate * rateScale;
		}
	}
	return false;
}

void Boss::ShootRifle()
{
	Vector3 muzzle = GetBonePosition(m_muzzleBoneId, MUZZLE_FALLBACK_OFFSET);
	Vector3 direction = GetPlayerAimPosition() - muzzle;
	direction.Normalize();
	direction.x += RandomRange(SHOT_SPREAD);
	direction.y += RandomRange(SHOT_SPREAD);
	direction.z += RandomRange(SHOT_SPREAD);
	direction.Normalize();

	PlayClip(enAnimationClip_Shoot, 1.0f, SHOOT_BLEND_TIME);
	m_isAnimationLocked = true;

	EnemyBullet* bullet = NewGO<EnemyBullet>(0, ObjectName::ENEMY_BULLET);
	bullet->Init(muzzle, direction, SHOT_DAMAGE);
	EffectManager* effect = EffectManager::Get();
	if (effect != nullptr) {
		effect->PlayMuzzleFlash(muzzle, direction, FLASH_SCALE);
	}
	SoundList::PlayAt(SoundId::EnemyShot, SHOT_VOLUME, muzzle, SHOT_SOUND_RANGE);
}

void Boss::StartThrow()
{
	m_attackTimer = THROW_TIME;
	m_isGrenadeReleased = false;
	PlayClip(enAnimationClip_Throw, THROW_ANIMATION_SPEED, ANIMATION_BLEND_TIME);
	m_isAnimationLocked = true;
}

void Boss::ReleaseGrenade()
{
	m_isGrenadeReleased = true;
	m_grenadeCooldown = GRENADE_COOLDOWN;
	if (m_player == nullptr) {
		return;
	}
	Vector3 start = GetBonePosition(m_rightHandBoneId, HAND_FALLBACK_OFFSET);
	Vector3 target = m_player->GetPosition();
	target.x += RandomRange(GRENADE_TARGET_SPREAD);
	target.z += RandomRange(GRENADE_TARGET_SPREAD);
	Vector3 toTarget = target - start;
	float horizontal = sqrtf(toTarget.x * toTarget.x + toTarget.z * toTarget.z);
	float flightTime = MathUtil::Clamp(horizontal / GRENADE_FLIGHT_SPEED, GRENADE_FLIGHT_MIN, GRENADE_FLIGHT_MAX);
	Vector3 velocity = toTarget / flightTime;
	velocity.y += 0.5f * GRAVITY * flightTime;

	Grenade* grenade = NewGO<Grenade>(0, ObjectName::GRENADE);
	grenade->Init(start, velocity, GRENADE_DAMAGE);
}

void Boss::TurnToPlayer(float deltaTime)
{
	if (m_player == nullptr) {
		return;
	}
	Vector3 toPlayer = m_player->GetPosition() - m_position;
	toPlayer.y = 0.0f;
	if (toPlayer.LengthSq() < 1.0f) {
		return;
	}
	float diff = AngleDiff(m_yaw, MathUtil::YawFromDirection(toPlayer));
	float step = TURN_SPEED * deltaTime;
	m_yaw += fabsf(diff) <= step ? diff : (diff > 0.0f ? step : -step);
}

void Boss::PlayClip(EnAnimationClip clip, float speed, float blendTime)
{
	if (clip == m_currentAnimation && clip != enAnimationClip_Idle) {
		m_model.PlayAnimation(enAnimationClip_Idle, 0.0f);
		blendTime = 0.0f;
	}
	m_model.PlayAnimation(clip, blendTime);
	m_model.SetAnimationSpeed(speed);
	m_currentAnimation = clip;
}

void Boss::UpdateAnimation()
{
	if (m_isAnimationLocked) {
		if (m_model.IsPlayingAnimation()) {
			return;
		}
		m_isAnimationLocked = false;
	}
	EnAnimationClip target = m_phase == enPhase_Ground ? ChooseMoveClip() : enAnimationClip_Idle;
	if (m_currentAnimation != target) {
		PlayClip(target, 1.0f, ANIMATION_BLEND_TIME);
	}
}

void Boss::UpdateJets(float deltaTime)
{
	if (!m_isJetOn) {
		return;
	}
	m_jetFlicker += JET_FLICKER_SPEED * deltaTime;
	Quaternion down;
	down.SetRotation(Vector3::AxisZ, Vector3::Down);
	Vector3 lightPosition = Vector3::Zero;
	for (int i = 0; i < 2; i++) {
		Jet& jet = m_jets[i];
		Vector3 position = GetBonePosition(jet.boneId, jet.fallbackOffset);
		float flicker = 1.0f + sinf(m_jetFlicker + i * 1.7f) * JET_FLICKER_RATE + RandomRange(JET_FLICKER_RATE * 0.5f);
		float scale = JET_SCALE * flicker;
		jet.flame.SetPosition(position);
		jet.flame.SetRotation(down);
		jet.flame.SetScale({ scale, scale, scale * JET_LENGTH_RATE });
		jet.flame.Update();
		lightPosition += position * 0.5f;
	}
	lightPosition.y -= JET_LIGHT_DOWN;
	float flicker = (1.0f + sinf(m_jetFlicker * 0.7f) * JET_FLICKER_RATE) * (m_isJetSputterOn ? 1.0f : 0.15f);
	m_jetLight->SetPosition(lightPosition);
	m_jetLight->SetColor(JET_LIGHT_COLOR * flicker);
	m_jetLight->Update();
}

void Boss::UpdateJetSound()
{
	if (m_jetSound == nullptr) {
		return;
	}
	float distance = (m_position - g_camera3D->GetPosition()).Length();
	float rate = MathUtil::Clamp01(1.0f - distance / JET_SOUND_RANGE);
	m_jetSound->SetVolume(JET_SOUND_VOLUME * rate * rate);
}

void Boss::StopJets()
{
	m_isJetOn = false;
	if (m_jetLight != nullptr) {
		m_jetLight->SetColor(Vector3::Zero);
		m_jetLight->Update();
	}
	SoundList::StopLoop(m_jetSound);
}

bool Boss::CanSeePlayer() const
{
	if (m_player == nullptr || m_player->IsDead() || m_player->IsUnderground()) {
		return false;
	}
	Vector3 eye = m_position;
	eye.y += EYE_HEIGHT;
	Vector3 target = GetPlayerAimPosition();
	if ((target - eye).Length() > SIGHT_RANGE) {
		return false;
	}
	Vector3 direction = target - eye;
	direction.Normalize();
	return !IsSightBlocked(eye, target - direction * SIGHT_RAY_MARGIN);
}

bool Boss::IsSightBlocked(const Vector3& start, const Vector3& end) const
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

float Boss::FindFloorY(const Vector3& position, bool& isFound) const
{
	Vector3 start = position;
	start.y -= 2.0f;
	Vector3 end = position;
	end.y -= FLOOR_RAY_LENGTH;
	Vector3 hitPos;
	isFound = PhysicsWorld::GetInstance()->RayTest(start, end, hitPos);
	return isFound ? hitPos.y : end.y;
}

float Boss::FindCeilingY(const Vector3& position, bool& isFound) const
{
	Vector3 start = position;
	start.y += BODY_HEIGHT + 5.0f;
	Vector3 end = position;
	end.y += CEILING_RAY_LENGTH;
	Vector3 hitPos;
	isFound = PhysicsWorld::GetInstance()->RayTest(start, end, hitPos);
	return isFound ? hitPos.y : end.y;
}

Vector3 Boss::GetBonePosition(int boneId, const Vector3& fallbackOffset) const
{
	if (boneId >= 0) {
		const Matrix& world = m_model.GetBone(boneId)->GetWorldMatrix();
		return { world.m[3][0], world.m[3][1], world.m[3][2] };
	}
	Vector3 offset = fallbackOffset;
	m_rotation.Apply(offset);
	return m_position + offset;
}

Vector3 Boss::GetPlayerAimPosition() const
{
	Vector3 target = m_player->GetPosition();
	target.y += m_player->IsDiving() ? DIVING_AIM_HEIGHT : PLAYER_AIM_HEIGHT;
	return target;
}

void Boss::OnDamage()
{
	if (m_phase == enPhase_Air && GetHp() <= static_cast<int>(MAX_HP * BREAKDOWN_HP_RATE)) {
		StartBreakdown();
		return;
	}
	if (!m_isBattle) {
		m_isBattle = true;
		StartRest(FIRST_ATTACK_DELAY);
	}
	if (m_hitCooldown > 0.0f || m_attack == enAttack_Grenade) {
		return;
	}
	m_hitCooldown = HIT_COOLDOWN;
	PlayClip(enAnimationClip_Hit, HIT_ANIMATION_SPEED, SHOOT_BLEND_TIME);
	m_isAnimationLocked = true;
}

void Boss::OnDead()
{
	m_isAnimationLocked = true;
	PlayClip(enAnimationClip_Death, 1.0f, DEATH_BLEND_TIME);
	StopJets();
	bool isFound = false;
	m_deathFloorY = FindFloorY(m_position, isFound);
	if (!isFound) {
		m_deathFloorY = m_position.y;
	}
	m_deathSpeedY = 0.0f;
	m_deathTimer = 0.0f;
}

void Boss::UpdateDeath()
{
	float deltaTime = g_gameTime->GetFrameDeltaTime();
	m_deathTimer += deltaTime;
	if (m_position.y > m_deathFloorY) {
		m_deathSpeedY -= GRAVITY * deltaTime;
		m_position.y = max(m_deathFloorY, m_position.y + m_deathSpeedY * deltaTime);
	}
	m_model.SetPosition(m_position);
	m_model.SetRotation(m_rotation);
	m_model.SetScale({ m_modelScale, m_modelScale, m_modelScale });
	m_model.Update();
	if (m_deathTimer >= DEFEAT_DELAY) {
		m_isDefeated = true;
	}
}

void Boss::Render(RenderContext& rc)
{
	EnemyBase::Render(rc);
	if (IsDead() || !m_isJetOn || !m_isJetSputterOn) {
		return;
	}
	for (auto& jet : m_jets) {
		jet.flame.Draw(rc);
	}
}
