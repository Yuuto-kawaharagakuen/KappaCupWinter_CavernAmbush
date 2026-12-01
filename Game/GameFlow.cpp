#include "stdafx.h"
#include "GameFlow.h"
#include "ObjectNames.h"

namespace
{
	const char* const STAGE_LEVEL_PATHS[] = {
		"Assets/level3D/Stage1.tkl",
		"Assets/level3D/Stage2.tkl",
		"Assets/level3D/BossRoom.tkl",
	};
	const wchar_t* const STAGE_NAMES[] = {
		L"砂賊の坑道",
		L"賊の本拠地",
		L"頭目の間",
	};
	const wchar_t* const STAGE_LABELS[] = {
		L"STAGE 1",
		L"STAGE 2",
		L"FINAL STAGE",
	};
	const int STAGE_COUNT = sizeof(STAGE_LEVEL_PATHS) / sizeof(STAGE_LEVEL_PATHS[0]);
	const int BOSS_STAGE = STAGE_COUNT - 1;
}

GameFlow* GameFlow::Get()
{
	GameFlow* flow = FindGO<GameFlow>(ObjectName::GAME_FLOW);
	if (flow == nullptr) {
		flow = NewGO<GameFlow>(0, ObjectName::GAME_FLOW);
	}
	return flow;
}

void GameFlow::StartNewGame()
{
	m_currentStage = 0;
	m_retryStage = 0;
	m_isEnteredFromBack = false;
	m_hasKey = false;
	m_isKeyDropped = false;
	m_totalTime = 0.0f;
	m_retryCount = 0;
	for (auto& stage : m_stages) {
		stage = StageRecord();
	}
}

void GameFlow::SaveStageEntry()
{
	m_stages[m_currentStage].isVisited = true;
	m_entryStage = m_stages[m_currentStage];
	m_entryHasKey = m_hasKey;
	m_entryIsKeyDropped = m_isKeyDropped;
	m_entryKeyDropPosition = m_keyDropPosition;
}

void GameFlow::Retry()
{
	m_currentStage = m_retryStage;
	m_stages[m_currentStage] = m_entryStage;
	m_hasKey = m_entryHasKey;
	m_isKeyDropped = m_entryIsKeyDropped;
	m_keyDropPosition = m_entryKeyDropPosition;
	m_retryCount++;
}

void GameFlow::AddPlayTime(float time)
{
	m_totalTime += time;
}

bool GameFlow::ClearCurrentStage(float stageTime)
{
	AddPlayTime(stageTime);
	if (m_currentStage + 1 >= STAGE_COUNT) {
		return true;
	}
	m_currentStage++;
	m_retryStage = m_currentStage;
	m_isEnteredFromBack = false;
	if (m_currentStage == BOSS_STAGE) {
		m_hasKey = false;
	}
	return false;
}

void GameFlow::ReturnToPreviousStage(float stageTime)
{
	AddPlayTime(stageTime);
	if (m_currentStage <= 0) {
		return;
	}
	m_currentStage--;
	m_retryStage = m_currentStage;
	m_isEnteredFromBack = true;
}

bool GameFlow::CanRetry() const
{
	return m_currentStage != BOSS_STAGE;
}

bool GameFlow::IsBossStage(int stage) const
{
	return stage == BOSS_STAGE;
}

const char* GameFlow::GetStageLevelPath() const
{
	return STAGE_LEVEL_PATHS[m_currentStage];
}

void GameFlow::SetSoldierCount(int stage, int count)
{
	m_stages[stage].soldierCount = min(count, MAX_SOLDIERS);
}

bool GameFlow::IsSoldierKilled(int stage, int index) const
{
	if (index < 0 || index >= MAX_SOLDIERS) {
		return false;
	}
	return m_stages[stage].killed[index];
}

void GameFlow::SetSoldierKilled(int index)
{
	if (index < 0 || index >= MAX_SOLDIERS) {
		return;
	}
	m_stages[m_currentStage].killed[index] = true;
}

int GameFlow::GetRemainingSoldiers(int stage) const
{
	const StageRecord& record = m_stages[stage];
	int remaining = 0;
	for (int i = 0; i < record.soldierCount; i++) {
		if (!record.killed[i]) {
			remaining++;
		}
	}
	return remaining;
}

bool GameFlow::IsStageVisited(int stage) const
{
	return m_stages[stage].isVisited;
}

int GameFlow::GetKilledSoldierTotal() const
{
	int total = 0;
	for (const StageRecord& record : m_stages) {
		for (int i = 0; i < record.soldierCount; i++) {
			if (record.killed[i]) {
				total++;
			}
		}
	}
	return total;
}

const char* GameFlow::GetLevelPath(int stage)
{
	return STAGE_LEVEL_PATHS[stage];
}

const wchar_t* GameFlow::GetStageName(int stage)
{
	return STAGE_NAMES[stage];
}

const wchar_t* GameFlow::GetStageLabel(int stage)
{
	return STAGE_LABELS[stage];
}
