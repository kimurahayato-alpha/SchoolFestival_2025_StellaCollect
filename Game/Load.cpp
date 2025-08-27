#include "stdafx.h"
#include "Load.h"

namespace
{
	const Vector3	SCALE = Vector3(2.16f, 2.16f, 1.0f);
	const Vector3	POSITIOIN = Vector3(-128.0f, 0.0f, 0.0f);
}


Load::Load()
{
}

Load::~Load()
{
}

bool Load::Start()
{
	m_spriteRender.Init("Assets/sprite/loadstart.DDS", 1920.0f, 1080.0f);
	m_spriteRender.SetScale(SCALE);
	m_spriteRender.SetPosition(POSITIOIN);
	return true;
}

void Load::Update()
{
	switch (m_state) {
	case enState_LoadIn:
	m_currentAlpha -= 2.0f * g_gameTime->GetFrameDeltaTime();
	if (m_currentAlpha <= 0.0f) {
		m_currentAlpha = 0.0f;
		m_state = enState_Idle;
	}
		break;
	case enState_LoadOut:
		m_currentAlpha += 2.0f * g_gameTime->GetFrameDeltaTime();
	if (m_currentAlpha >= 1.0f) {
		m_currentAlpha = 1.0f;
		m_state = enState_Idle;
	}
		break;
	case enState_Idle:

		break;
	}
}

void Load::Render(RenderContext& rc)
{
	if (m_currentAlpha > 0.0f) {
		m_spriteRender.SetMulColor({ 1.0f, 1.0f, 1.0f, m_currentAlpha });
		m_spriteRender.Draw(rc);
	}
}
