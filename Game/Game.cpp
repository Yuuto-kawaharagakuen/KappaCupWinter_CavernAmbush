#include "stdafx.h"
#include "Game.h"
#include "Player.h"
#include "Stage.h"
#include "PlayerUI.h"
#include "GameOver.h"
#include "GameClear.h"
#include "GameFlow.h"
#include "Fade.h"
#include "Soldier.h"
#include "EnemyBullet.h"
#include "Boss.h"
#include "Grenade.h"
#include "KeyItem.h"
#include "EffectManager.h"
#include "SoundList.h"
#include "ObjectNames.h"

namespace
{
	const float TUNNEL_FADE_TIME = 0.9f;
	const float TUNNEL_FADE_IN_TIME = 1.0f;
	const Vector3 TUNNEL_FADE_COLOR = { 0.11f, 0.08f, 0.045f };
	const wchar_t* const TRANSITION_CAPTION = L"移動中...";
	const float DOOR_FADE_TIME = 1.2f;
	const float CLEAR_FOCUS_HEIGHT = 140.0f;
	const float AREA_TITLE_DELAY = 0.8f;
	const float FLOOR_RAY_TOP = 280.0f;
	const float FLOOR_RAY_BOTTOM = -600.0f;
	const float SPAWN_HEIGHT_OFFSET = 5.0f;
	const float EXIT_RADIUS = 120.0f;
	const float EXIT_ARM_DISTANCE = 300.0f;
	const float BGM_VOLUME = 0.35f;
	const float BGM_FADE_IN_TIME = 1.5f;
	const float BGM_FADE_OUT_TIME = 1.0f;
	const float BOSS_START_YAW = -90.0f;
	const float BOSS_DOOR_RADIUS = 220.0f;
	const float DOOR_MESSAGE_TIME = 3.0f;
	const int KEY_STAGE = 1;

	struct SoldierData
	{
		float x;
		float z;
		float patrolX;
		float patrolZ;
		float yaw;
		Soldier::EnType type;
		Soldier::EnPersonality personality;
	};
	const SoldierData STAGE1_SOLDIERS[] = {
		{ -2356.0f, 0.0f, -2356.0f, 0.0f, -110.0f, Soldier::enType_Normal, Soldier::enPersonality_Ambusher },
		{ -857.0f, -536.0f, -428.0f, -804.0f, 0.0f, Soldier::enType_Normal, Soldier::enPersonality_Rifleman },
		{ -321.0f, 321.0f, 321.0f, 214.0f, 90.0f, Soldier::enType_Normal, Soldier::enPersonality_Rusher },
		{ 1339.0f, 161.0f, 1768.0f, -54.0f, -90.0f, Soldier::enType_Normal, Soldier::enPersonality_Cautious },
		{ 2785.0f, -589.0f, 2838.0f, -161.0f, 180.0f, Soldier::enType_Normal, Soldier::enPersonality_Rifleman },
		{ 2946.0f, 161.0f, 2946.0f, 161.0f, -90.0f, Soldier::enType_Normal, Soldier::enPersonality_Ambusher },
	};
	const SoldierData STAGE2_SOLDIERS[] = {
		{ -2838.0f, 107.0f, -2892.0f, 589.0f, 90.0f, Soldier::enType_Normal, Soldier::enPersonality_Rusher },
		{ -1071.0f, -214.0f, -750.0f, 321.0f, 150.0f, Soldier::enType_Normal, Soldier::enPersonality_Cautious },
		{ 214.0f, 482.0f, 964.0f, 268.0f, -90.0f, Soldier::enType_Shield, Soldier::enPersonality_Rifleman },
		{ 857.0f, -482.0f, 1285.0f, -161.0f, -90.0f, Soldier::enType_Normal, Soldier::enPersonality_Rifleman },
		{ -1714.0f, -2035.0f, -1392.0f, -2410.0f, 180.0f, Soldier::enType_Normal, Soldier::enPersonality_Cautious },
		{ 214.0f, 2303.0f, 214.0f, 2303.0f, 180.0f, Soldier::enType_Shield, Soldier::enPersonality_Rifleman },
		{ 1714.0f, -1874.0f, 1714.0f, -1874.0f, -32.0f, Soldier::enType_Normal, Soldier::enPersonality_Ambusher },
		{ 3159.0f, -107.0f, 2892.0f, 268.0f, -90.0f, Soldier::enType_Captain, Soldier::enPersonality_Rifleman },
		{ 3427.0f, 375.0f, 3320.0f, -268.0f, -90.0f, Soldier::enType_Shield, Soldier::enPersonality_Rifleman },
	};
	struct StageSoldiers
	{
		const SoldierData* data;
		int count;
	};
	const StageSoldiers STAGE_SOLDIERS[] = {
		{ STAGE1_SOLDIERS, sizeof(STAGE1_SOLDIERS) / sizeof(STAGE1_SOLDIERS[0]) },
		{ STAGE2_SOLDIERS, sizeof(STAGE2_SOLDIERS) / sizeof(STAGE2_SOLDIERS[0]) },
		{ nullptr, 0 },
	};

	Vector3 FindFloorPosition(float x, float z, float fallbackY)
	{
		Vector3 top = { x, FLOOR_RAY_TOP, z };
		Vector3 bottom = { x, FLOOR_RAY_BOTTOM, z };
		Vector3 hitPos;
		if (PhysicsWorld::GetInstance()->RayTest(top, bottom, hitPos)) {
			hitPos.y += SPAWN_HEIGHT_OFFSET;
			return hitPos;
		}
		return { x, fallbackY, z };
	}
}

Game::Game()
{
}

Game::~Game()
{
	SoundList::StopLoop(m_bgm);
	DeleteGO(m_player);
	DeleteGO(m_stage);
	DeleteGO(m_playerUI);
	DeleteGO(m_effectManager);
	QueryGOs<EnemyBase>(ObjectName::ENEMY, [](EnemyBase* enemy) {
		DeleteGO(enemy);
		return true;
	});
	QueryGOs<EnemyBullet>(ObjectName::ENEMY_BULLET, [](EnemyBullet* bullet) {
		DeleteGO(bullet);
		return true;
	});
	QueryGOs<Grenade>(ObjectName::GRENADE, [](Grenade* grenade) {
		DeleteGO(grenade);
		return true;
	});
	QueryGOs<KeyItem>(ObjectName::KEY_ITEM, [](KeyItem* key) {
		DeleteGO(key);
		return true;
	});
}

bool Game::Start()
{
	m_fade = Fade::Get();
	m_flow = GameFlow::Get();
	m_flow->SaveStageEntry();
	SoundList::Init();
	m_bgm = SoundList::PlayLoop(SoundId::GameBGM, 0.0f);

	m_stage = NewGO<Stage>(0, ObjectName::STAGE);
	m_stage->Load(m_flow->GetStageLevelPath());
	m_effectManager = NewGO<EffectManager>(0, ObjectName::EFFECT_MANAGER);

	m_player = NewGO<Player>(0, ObjectName::PLAYER);
	m_player->SetStartHp(m_flow->GetPlayerHp());
	if (m_flow->IsEnteredFromBack() && m_stage->HasExit()) {
		m_player->SetPosition(m_stage->GetExitPosition());
		m_player->SetStartDiving(true);
		m_isExitArmed = false;
	}
	else {
		m_player->SetPosition(m_stage->GetPlayerStartPosition());
		m_player->SetStartDiving(m_stage->IsPlayerStartDiving());
		m_isBackArmed = !m_stage->HasBack();
	}

	m_playerUI = NewGO<PlayerUI>(1, ObjectName::PLAYER_UI);
	m_playerUI->SetPlayer(m_player);
	int stage = m_flow->GetCurrentStage();
	m_playerUI->ShowAreaTitle(GameFlow::GetStageLabel(stage), GameFlow::GetStageName(stage), AREA_TITLE_DELAY);

	SpawnSoldiers(m_stage->GetPlayerStartPosition().y);
	if (m_stage->HasBossStart()) {
		m_boss = NewGO<Boss>(0, ObjectName::ENEMY);
		m_boss->SetPosition(m_stage->GetBossStartPosition());
		m_boss->SetYaw(BOSS_START_YAW);
		m_playerUI->SetBoss(m_boss);
	}
	if (m_flow->GetCurrentStage() == KEY_STAGE && m_flow->IsKeyDropped() && !m_flow->HasKey()) {
		SpawnKey(m_flow->GetKeyDropPosition());
	}
	return true;
}

void Game::SpawnSoldiers(float fallbackY)
{
	int stage = m_flow->GetCurrentStage();
	for (int i = 0; i < GameFlow::MAX_STAGES; i++) {
		m_flow->SetSoldierCount(i, STAGE_SOLDIERS[i].count);
	}
	const StageSoldiers& list = STAGE_SOLDIERS[stage];
	for (int i = 0; i < list.count; i++) {
		if (m_flow->IsSoldierKilled(stage, i)) {
			continue;
		}
		const SoldierData& data = list.data[i];
		Vector3 start = FindFloorPosition(data.x, data.z, fallbackY);
		Vector3 patrol = FindFloorPosition(data.patrolX, data.patrolZ, fallbackY);
		Soldier* soldier = NewGO<Soldier>(0, ObjectName::ENEMY);
		soldier->SetType(data.type);
		soldier->SetPersonality(data.personality);
		soldier->SetPosition(start);
		soldier->SetYaw(data.yaw);
		soldier->AddPatrolPoint(start);
		soldier->AddPatrolPoint(patrol);
		SpawnedSoldier spawned;
		spawned.soldier = soldier;
		spawned.index = i;
		spawned.isCaptain = data.type == Soldier::enType_Captain;
		m_soldiers.push_back(spawned);
	}
}

void Game::SpawnKey(const Vector3& position)
{
	KeyItem* key = NewGO<KeyItem>(0, ObjectName::KEY_ITEM);
	key->SetPosition(position);
}

void Game::Update()
{
	UpdateBgm();
	if (m_transition != enTransition_None) {
		UpdateTransition();
		return;
	}
	if (m_player->IsDead()) {
		UpdateGameOver();
		return;
	}

	if (!m_player->IsWorldPaused()) {
		m_clearTime += g_gameTime->GetFrameDeltaTime();
	}
	UpdateSoldiers();
	if (m_boss != nullptr && m_boss->IsDead()) {
		if (!m_isClearShown) {
			m_isClearShown = true;
			m_flow->ClearCurrentStage(m_clearTime);
			m_player->Freeze();
			m_playerUI->SetHidden(true);
			Vector3 focus = m_boss->GetPosition();
			focus.y += CLEAR_FOCUS_HEIGHT;
			GameClear* clear = NewGO<GameClear>(0, ObjectName::GAME_CLEAR);
			clear->SetFocus(focus);
		}
		return;
	}
	UpdateExit();
}

void Game::UpdateSoldiers()
{
	for (auto& spawned : m_soldiers) {
		if (spawned.isRecorded || !spawned.soldier->IsDead()) {
			continue;
		}
		spawned.isRecorded = true;
		m_flow->SetSoldierKilled(spawned.index);
		if (spawned.isCaptain && !m_flow->HasKey()) {
			m_flow->DropKey(spawned.soldier->GetPosition());
			SpawnKey(spawned.soldier->GetPosition());
			m_playerUI->ShowMessage(L"カギがドロップした", DOOR_MESSAGE_TIME);
		}
	}
	int stage = m_flow->GetCurrentStage();
	m_playerUI->SetEnemyCount(m_flow->GetRemainingSoldiers(stage), STAGE_SOLDIERS[stage].count > 0);
	UpdateObjectives();
}

void Game::UpdateObjectives()
{
	int stage = m_flow->GetCurrentStage();
	if (m_flow->IsBossStage(stage)) {
		m_playerUI->SetObjective(0, L"賊の頭目を倒す", m_boss != nullptr && m_boss->IsDead());
		m_playerUI->SetObjective(1, nullptr, false);
		m_playerUI->SetObjective(2, nullptr, false);
		return;
	}
	int stage1Remaining = m_flow->GetRemainingSoldiers(0);
	int stage2Remaining = m_flow->GetRemainingSoldiers(1);
	int remaining = stage1Remaining + stage2Remaining;
	wchar_t soldierText[64];
	if (remaining > 0) {
		swprintf_s(soldierText, L"兵士を全滅させる  あと %d人", remaining);
	}
	else {
		swprintf_s(soldierText, L"兵士を全滅させる");
	}
	m_playerUI->SetObjective(0, soldierText, remaining == 0);

	bool hasKey = m_flow->HasKey();
	m_playerUI->SetObjective(1, L"ボス部屋へのカギを入手する", hasKey);

	bool isReady = remaining == 0 && hasKey;
	const wchar_t* next = nullptr;
	if (stage == 0) {
		if (isReady) {
			next = L"ステージ2の奥の扉へ向かう";
		}
		else if (stage1Remaining == 0) {
			next = L"次のステージに向かう";
		}
	}
	else {
		if (isReady) {
			next = L"奥の扉からボス部屋へ向かう";
		}
		else if (stage2Remaining == 0 && stage1Remaining > 0) {
			next = L"ステージ1に戻る";
		}
	}
	m_playerUI->SetObjective(2, next, false);
}

void Game::UpdateBgm()
{
	if (m_bgm == nullptr) {
		return;
	}
	float deltaTime = g_gameTime->GetFrameDeltaTime();
	if (m_transition != enTransition_None || m_isGameOver || m_isClearShown) {
		m_bgmVolume = max(0.0f, m_bgmVolume - BGM_VOLUME * deltaTime / BGM_FADE_OUT_TIME);
	}
	else {
		m_bgmVolume = min(BGM_VOLUME, m_bgmVolume + BGM_VOLUME * deltaTime / BGM_FADE_IN_TIME);
	}
	m_bgm->SetVolume(m_bgmVolume);
}

void Game::UpdateExit()
{
	if (m_doorMessageTimer > 0.0f) {
		m_doorMessageTimer -= g_gameTime->GetFrameDeltaTime();
	}
	if (m_player->IsSwitching()) {
		return;
	}
	if (m_stage->HasExit()) {
		if (!m_isExitArmed && !IsNear(m_stage->GetExitPosition(), EXIT_ARM_DISTANCE)) {
			m_isExitArmed = true;
		}
		if (m_isExitArmed && m_player->IsDiving() && IsNear(m_stage->GetExitPosition(), EXIT_RADIUS)) {
			StartTransition(enTransition_Next, TUNNEL_FADE_TIME, TUNNEL_FADE_COLOR, TRANSITION_CAPTION);
			SoundList::Play(SoundId::PlayerDive, 0.7f, 0.8f);
			return;
		}
	}
	if (m_stage->HasBack()) {
		if (!m_isBackArmed && !IsNear(m_stage->GetBackPosition(), EXIT_ARM_DISTANCE)) {
			m_isBackArmed = true;
		}
		if (m_isBackArmed && m_player->IsDiving() && IsNear(m_stage->GetBackPosition(), EXIT_RADIUS)) {
			StartTransition(enTransition_Back, TUNNEL_FADE_TIME, TUNNEL_FADE_COLOR, TRANSITION_CAPTION);
			SoundList::Play(SoundId::PlayerDive, 0.7f, 0.8f);
			return;
		}
	}
	if (m_stage->HasBossDoor() && !m_player->IsDiving() && IsNear(m_stage->GetBossDoorPosition(), BOSS_DOOR_RADIUS)) {
		UpdateBossDoor();
	}
}

void Game::UpdateBossDoor()
{
	int stage1Remaining = m_flow->GetRemainingSoldiers(0);
	int stage2Remaining = m_flow->GetRemainingSoldiers(1);
	if (m_flow->HasKey() && stage1Remaining == 0 && stage2Remaining == 0) {
		StartTransition(enTransition_Next, DOOR_FADE_TIME, Vector3::Zero, TRANSITION_CAPTION);
		SoundList::Play(SoundId::PlayerGunRaise, 1.0f, 0.6f);
		return;
	}
	if (m_doorMessageTimer > 0.0f) {
		return;
	}
	m_doorMessageTimer = DOOR_MESSAGE_TIME;
	if (stage1Remaining > 0 || stage2Remaining > 0) {
		wchar_t text[64];
		swprintf_s(text, L"兵士が残っている ステージ1 %d人 \nステージ2 %d人", stage1Remaining, stage2Remaining);
		m_playerUI->ShowMessage(text, DOOR_MESSAGE_TIME);
	}
	else {
		m_playerUI->ShowMessage(L"扉にカギがかかっている 誰かがカギを持っているかもしれない", DOOR_MESSAGE_TIME);
	}
}

void Game::StartStageMove(bool isBack)
{
	StartTransition(isBack ? enTransition_Back : enTransition_Next, TUNNEL_FADE_TIME, TUNNEL_FADE_COLOR, TRANSITION_CAPTION);
}

void Game::StartTransition(EnTransition transition, float fadeTime, const Vector3& color, const wchar_t* caption)
{
	m_transition = transition;
	m_transitionFadeInTime = caption != nullptr && color.x > 0.0f ? TUNNEL_FADE_IN_TIME : Fade::DEFAULT_TIME;
	m_fade->StartFadeOut(fadeTime, color, caption);
}

bool Game::IsNear(const Vector3& position, float radius) const
{
	Vector3 diff = position - m_player->GetPosition();
	diff.y = 0.0f;
	return diff.Length() <= radius;
}

void Game::UpdateTransition()
{
	if (!m_fade->IsBlack()) {
		return;
	}
	m_flow->SetPlayerHp(m_player->GetHp());
	if (m_transition == enTransition_Back) {
		m_flow->ReturnToPreviousStage(m_clearTime);
		NewGO<Game>(0, ObjectName::GAME);
	}
	else if (m_flow->ClearCurrentStage(m_clearTime)) {
		NewGO<GameClear>(0, ObjectName::GAME_CLEAR);
	}
	else {
		NewGO<Game>(0, ObjectName::GAME);
	}
	m_fade->StartFadeIn(m_transitionFadeInTime);
	DeleteGO(this);
}

void Game::UpdateGameOver()
{
	if (m_isGameOver) {
		return;
	}
	m_isGameOver = true;
	m_flow->AddPlayTime(m_clearTime);
	m_player->Freeze();
	m_playerUI->SetHidden(true);
	NewGO<GameOver>(0, ObjectName::GAME_OVER);
}

void Game::Render(RenderContext& rc)
{
}
