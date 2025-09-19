#include "stdafx.h"
#include "Title.h"
#include "Game.h"
#include "Random.h"

Title::Title()
{
	m_titleRender.Init("Assets/sprite/title.dds", 1920.0f, 1080.0f);
	g_soundEngine->ResistWaveFileBank(2, "Assets/music/title.wav");
	titleBGM = NewGO<SoundSource>(2);
	titleBGM->Init(2);
	titleBGM->Play(true);
}

Title::~Title()
{

}

void Title::Update()
{
	
	//Aボタンを押すとゲームシーンに移行する
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		NewGO<Game>(0, "game");
		DeleteGO(this);
		DeleteGO(titleBGM);
	}
}

void Title::Render(RenderContext& rc)
{
	m_titleRender.Draw(rc);
}
