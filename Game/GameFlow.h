#pragma once

class GameFlow : public IGameObject
{
public:
	static const int MAX_STAGES = 3;
	static const int MAX_SOLDIERS = 16;

	static GameFlow* Get();

	void StartNewGame();
	void Retry();
	bool ClearCurrentStage(float stageTime);
	void ReturnToPreviousStage(float stageTime);
	void AddPlayTime(float time);
	void SaveStageEntry();

	const char* GetStageLevelPath() const;
	bool CanRetry() const;
	bool IsBossStage(int stage) const;
	int GetCurrentStage() const
	{
		return m_currentStage;
	}
	int GetRetryStage() const
	{
		return m_retryStage;
	}
	bool IsEnteredFromBack() const
	{
		return m_isEnteredFromBack;
	}
	bool HasKey() const
	{
		return m_hasKey;
	}
	void SetHasKey(bool hasKey)
	{
		m_hasKey = hasKey;
	}
	bool IsKeyDropped() const
	{
		return m_isKeyDropped;
	}
	const Vector3& GetKeyDropPosition() const
	{
		return m_keyDropPosition;
	}
	void DropKey(const Vector3& position)
	{
		m_isKeyDropped = true;
		m_keyDropPosition = position;
	}
	float GetTotalTime() const
	{
		return m_totalTime;
	}
	int GetRetryCount() const
	{
		return m_retryCount;
	}
	int GetPlayerHp() const
	{
		return m_playerHp;
	}
	void SetPlayerHp(int hp)
	{
		m_playerHp = hp;
	}

	void SetSoldierCount(int stage, int count);
	bool IsSoldierKilled(int stage, int index) const;
	void SetSoldierKilled(int index);
	int GetRemainingSoldiers(int stage) const;
	bool IsStageVisited(int stage) const;
	int GetKilledSoldierTotal() const;
	static const char* GetLevelPath(int stage);
	static const wchar_t* GetStageName(int stage);
	static const wchar_t* GetStageLabel(int stage);

private:
	struct StageRecord
	{
		bool killed[MAX_SOLDIERS] = {};
		int soldierCount = 0;
		bool isVisited = false;
	};

	int m_currentStage = 0;
	int m_retryStage = 0;
	bool m_isEnteredFromBack = false;
	bool m_hasKey = false;
	bool m_isKeyDropped = false;
	Vector3 m_keyDropPosition = Vector3::Zero;
	float m_totalTime = 0.0f;
	int m_retryCount = 0;
	int m_playerHp = -1;
	StageRecord m_stages[MAX_STAGES];
	StageRecord m_entryStage;
	bool m_entryHasKey = false;
	bool m_entryIsKeyDropped = false;
	Vector3 m_entryKeyDropPosition = Vector3::Zero;
};
