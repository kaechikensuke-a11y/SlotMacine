#include "stdafx.h"
#include "GameOver.h"
#include "Title.h"

GameOver::GameOver()
{
	m_gameOverRender.Init("Assets/sprite/GameOver.dds", 1920.0f, 1080.0f);
	g_soundEngine->ResistWaveFileBank(3, "Assets/music/gameover.wav");
	gameOverBGM = NewGO<SoundSource>(3);
	gameOverBGM->Init(3);
	gameOverBGM->Play(true);
}

GameOver::~GameOver()
{

}

void GameOver::Update()
{
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		NewGO<Title>(0, "title");
		DeleteGO(this);
		DeleteGO(gameOverBGM);
	}
}

void GameOver::Render(RenderContext& rc)
{
	m_gameOverRender.Draw(rc);
}