#include "stdafx.h"
#include "TimerItem.h"
#include "Player.h"
#include "Game.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"

TimerItem::TimerItem()
{
	m_modelRender.Init("Assets/stage/timeritem.tkm");
	m_player = FindGO<Player>("player");
	m_game = FindGO<Game>("game");
	g_soundEngine->ResistWaveFileBank(2, "Assets/sound/Timeritemse.wav");
}

TimerItem::~TimerItem()
{

}

void TimerItem::Update()
{
	Rotation();

	m_modelRender.SetPosition(m_position);

	Vector3 diff = m_player->m_position - m_position;
	if (diff.Length() <= 60.0f)
	{
		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(2);
		se->SetVolume(3.5f);
		se->Play(false);
		m_game->m_timer += 30.0f;
		DeleteGO(this);
	}

	m_modelRender.Update();

}

	void TimerItem::Rotation()
	{
		m_rotation.AddRotationDegY(2.0f);

		m_modelRender.SetRotation(m_rotation);
	}

	void TimerItem::Render(RenderContext & rc)
	{
		m_modelRender.Draw(rc);
	}