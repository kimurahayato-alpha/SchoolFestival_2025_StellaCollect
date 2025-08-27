#include "stdafx.h"
#include "Game.h"
#include "Player.h"
#include "GameCamera.h"
#include "BackGround.h"
#include "GameClear.h"
#include "GameOver.h"
#include "sound/SoundEngine.h"
#include "Star.h"
#include "TimerItem.h"
#include "Load.h"



Game::Game()
{

}

Game::~Game()
{
	DeleteGO(m_player);
	DeleteGO(m_gameCamera);
	DeleteGO(gameBGM);
	DeleteGO(m_backGround);
}

bool Game::Start()
{
	m_player = NewGO<Player>(0, "player");
	m_gameCamera = NewGO<GameCamera>(0, "gamecamera");
	m_backGround = NewGO<BackGround>(0,"background");

	Star* star1 = NewGO<Star>(0, "star");
	star1->m_position = { -100.0f,150.0f,1050.0f };
	star1->m_firstPosition = star1->m_position;

	Star* star2 = NewGO<Star>(0, "star");
	star2->m_position = { 1290.0f,700.0f,-1125.0f };
	star2->m_firstPosition = star2->m_position;

	Star* star3 = NewGO<Star>(0, "star");
	star3->m_position = { -630.0f,150.0f,120.0f };
	star3->m_firstPosition = star3->m_position;

	Star* star4 = NewGO<Star>(0, "star");
	star4->m_position = { -1230.0f,450.0f,1300.0f };
	star4->m_firstPosition = star4->m_position;

	Star* star5 = NewGO<Star>(0, "star");
	star5->m_position = { 830.0f,750.0f,300.0f };
	star5->m_firstPosition = star5->m_position;

	Star* star6 = NewGO<Star>(0, "star");
	star6->m_position = { -700.0f,450.0f,-750.0f };
	star6->m_firstPosition = star6->m_position;

	TimerItem* item1 = NewGO<TimerItem>(0, "timeritem");
	item1->m_position = { 400.0f,170.0f,-400.0f };
	item1->m_firstPosition = item1->m_position;

	g_soundEngine->ResistWaveFileBank(1, "Assets/sound/Gamebgm.wav");
	gameBGM = NewGO<SoundSource>(0);
	gameBGM->Init(1);
	gameBGM->Play(true);

	m_fade = FindGO<Load>("load");
	m_fade->StartLoadIn();

	return true;
}

void Game::Update()
{
	// g_renderingEngine->DisableRaytracing();

	m_timer -= g_gameTime->GetFrameDeltaTime();
	int minute = (int)m_timer / 60;
	int sec = (int)m_timer % 60;

	wchar_t text[256];
	swprintf_s(text, 256, L"%02d:%02d", minute, sec);
	m_timerFontRender.SetText(text);
	m_timerFontRender.SetPosition({-100.0f,500.0f,0.0f});
	m_timerFontRender.SetScale({ 2.0f });
	m_timerFontRender.SetColor(g_vec4White);

	if (m_player->m_starCount == 6)
	{
		NewGO<GameClear>(0);
		DeleteGO(this);
	}

	if (m_timer <= 0.0f)
	{
		NewGO<GameOver>(0);
		DeleteGO(this);
	}

	
	m_modelRender.Update();
}

void Game::Render(RenderContext& rc)
{
	m_timerFontRender.Draw(rc);
}