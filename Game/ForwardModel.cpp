#include "stdafx.h"
#include "ForwardModel.h"

void ForwardModel::Init(ModelInitData& initData)
{
	initData.m_colorBufferFormat[0] = DXGI_FORMAT_R16G16B16A16_FLOAT;
	m_model.Init(initData);
	m_isInited = true;
	Update();
}

void ForwardModel::Update()
{
	if (!m_isInited) {
		return;
	}
	m_model.UpdateWorldMatrix(m_position, m_rotation, m_scale);
}

void ForwardModel::Draw(RenderContext& rc)
{
	if (!m_isInited || g_renderingEngine == nullptr) {
		return;
	}
	g_renderingEngine->AddRenderObject(this);
}

void ForwardModel::OnForwardRender(RenderContext& rc)
{
	m_model.Draw(rc);
}
