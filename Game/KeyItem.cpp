#include "stdafx.h"
#include "KeyItem.h"
#include "Player.h"
#include "PlayerUI.h"
#include "GameFlow.h"
#include "SoundList.h"
#include "ObjectNames.h"

namespace
{
	const char* const MODEL_PATH = "Assets/modelData/Prop_Key.tkm";
	const float FLOAT_HEIGHT = 60.0f;
	const float BOB_HEIGHT = 8.0f;
	const float BOB_SPEED = 2.5f;
	const float SPIN_SPEED = 90.0f;
	const float MODEL_SCALE = 1.0f;
	const float PICKUP_RADIUS = 120.0f;
	const float PICKUP_HEIGHT = 250.0f;
	const Vector3 LIGHT_COLOR = { 3.0f, 2.4f, 0.8f };
	const float LIGHT_RANGE = 260.0f;
	const float LIGHT_POW = 2.0f;
	const float MESSAGE_TIME = 3.0f;
	const float PICKUP_VOLUME = 0.9f;
}

KeyItem::KeyItem()
{
}

KeyItem::~KeyItem()
{
}

bool KeyItem::Start()
{
	m_player = FindGO<Player>(ObjectName::PLAYER);
	m_model.Init(MODEL_PATH);
	m_model.SetScale({ MODEL_SCALE, MODEL_SCALE, MODEL_SCALE });
	m_light.Init();
	m_light.SetColor(LIGHT_COLOR);
	m_light.SetRange(LIGHT_RANGE);
	m_light.SetAffectPowParam(LIGHT_POW);
	return true;
}

bool KeyItem::IsPlayerNear() const
{
	if (m_player == nullptr || m_player->IsDead()) {
		return false;
	}
	Vector3 diff = m_player->GetPosition() - m_basePosition;
	if (fabsf(diff.y) > PICKUP_HEIGHT) {
		return false;
	}
	diff.y = 0.0f;
	return diff.Length() <= PICKUP_RADIUS;
}

void KeyItem::Update()
{
	if (m_isTaken) {
		return;
	}
	if (IsPlayerNear()) {
		m_isTaken = true;
		GameFlow::Get()->SetHasKey(true);
		PlayerUI* playerUI = FindGO<PlayerUI>(ObjectName::PLAYER_UI);
		if (playerUI != nullptr) {
			playerUI->ShowMessage(L"隊長のカギを手に入れた", MESSAGE_TIME);
		}
		SoundList::Play(SoundId::MenuDecide, PICKUP_VOLUME);
		m_light.SetColor(Vector3::Zero);
		m_light.Update();
		DeleteGO(this);
		return;
	}

	m_timer += g_gameTime->GetFrameDeltaTime();
	Vector3 position = m_basePosition;
	position.y += FLOAT_HEIGHT + sinf(m_timer * BOB_SPEED) * BOB_HEIGHT;
	Quaternion rotation;
	rotation.SetRotationDegY(m_timer * SPIN_SPEED);
	m_model.SetPosition(position);
	m_model.SetRotation(rotation);
	m_model.Update();
	m_light.SetPosition(position);
	m_light.Update();
}

void KeyItem::Render(RenderContext& rc)
{
	if (!m_isTaken) {
		m_model.Draw(rc);
	}
}
