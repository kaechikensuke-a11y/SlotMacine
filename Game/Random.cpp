#include "stdafx.h"
#include "Random.h"
#include "Game.h"
#include <time.h>
#include "sound/SoundEngine.h"
#include "GameOver.h"

namespace 
{
	const std::string m_spriteFilePath = "Assets/sprite/";
	const std::string m_spriteExtension = ".dds";
	std::string fileNameOfFirstReel[reelCount][enRole_Num] = 
	{
		{{"Vip" },{"chery" },{"chery" },{"suika" },{"suika" },{"repray" },{"hazure"  },{"repray"  },{"repray" },{"repray"},{"hazure"  }},
		{{"Vip2"},{"chery2"},{"chery2"},{"suika2"},{"suika2"},{"repray2"},{"useless2"},{"useless2"},{"suika2" },{"chery2"},{"useless2"}},
		{{"Vip3"},{"hazure"},{"chery3"},{"chance"},{"suika3"},{"chery3" },{"hazure"  },{"hazure3" },{"chery3" },{"chance"},{"repray4" }}
	};

	Vector3 reelBasePos[reelCount] =
	{
		{-170.0f, -150.0f, 0.0f}, // 左リール
		{   0.0f, -150.0f, 0.0f}, // 中リール
		{ 170.0f, -150.0f, 0.0f}  // 右リール
	};
}

Random::Random()
{

	//ランダムにするおまじない
	srand(time(nullptr));

	slotRender.Init("Assets/sprite/SlotReal.dds", 500.0f, 220.0f);
	slotRender.SetPosition({0.0f, -150.0f, 0.0f});
	slotRender.Update();

	for (int i = 0; i < reelCount; i++)
	{
		std::string path = GetTexturePath(i, enRole_GOD_chery);
		reelRender[i].Init(path.c_str(), 150.0f, 200.0f);
		Vector3 pos = reelBasePos[i];
		reelRender[i].SetPosition(pos);
		reelRender[i].Update();
	}

	for (auto& flag : isStopReel) {
		flag = true;
	}

}

Random::~Random()
{

}

void Random::Update()
{
	switch (m_state)
	{
	case enSlotState_Idle:
		if (g_pad[0]->IsTrigger(enButtonStart))
		{
			g_soundEngine->ResistWaveFileBank(1, "Assets/music/reelstart.wav");
			reelBGM = NewGO<SoundSource>(1);
			reelBGM->Init(1);
			reelBGM->Play(false);
			result = LotteryResult();
			for (auto& flag : isStopReel) 
			{
				flag = false;
			}
			if (numberReel <= 0)
			{
				Resultview();
			}
			m_state = enSlotState_LeftReelPush;
			
		}
		break;

	case enSlotState_LeftReelPush:
		if (g_pad[0]->IsTrigger(enButtonDown))
		{
			isStopReel[0] = true;
			ConfirmedResult(0, result);
			g_soundEngine->ResistWaveFileBank(0, "Assets/music/push.wav");
			pushBGM = NewGO<SoundSource>(0);
			pushBGM->Init(0);
			pushBGM->Play(false);
			m_state = enSlotState_CenterReelPush;
		}
		break;

	case enSlotState_CenterReelPush:
		if (g_pad[0]->IsTrigger(enButtonLeft))
		{
			isStopReel[1] = true;
			ConfirmedResult(1, result);
			g_soundEngine->ResistWaveFileBank(0, "Assets/music/push.wav");
			pushBGM = NewGO<SoundSource>(0);
			pushBGM->Init(0);
			pushBGM->Play(false);
			m_state = enSlotState_RightReelPush;
		}
		break;

	case enSlotState_RightReelPush:
		if (g_pad[0]->IsTrigger(enButtonRight))
		{
			isStopReel[2] = true;
			ConfirmedResult(2, result);
			g_soundEngine->ResistWaveFileBank(0, "Assets/music/push.wav");
			pushBGM = NewGO<SoundSource>(0);
			pushBGM->Init(0);
			pushBGM->Play(false);
			m_state = enSlotState_Idle;
			numberReel--;
		
		}
		break;
	}

	for (int i = 0; i < reelCount; i++) {
		RotateReel(i);
	}
}

void Random::ConfirmedResult(int reelNum,int symbolIndex)
{
	std::string path = GetTexturePath(reelNum, symbolIndex);
	reelRender[reelNum].Init(path.c_str(), 150.0f, 200.0f);
	reelRender[reelNum].Update();
}

EnRole Random::LotteryResult()
{
	//ランダム関数を使って抽選する
	int slot = rand() % 65536;
	if (slot <= 3855)
	{
		return enRole_Replay;
	}
	else if (slot <= 7710) return enRole_Replay2;
	else if (slot <= 8530) return enRole_Suika;
	else if (slot <= 8740) return enRole_Strong_Chance;
	else if (slot <= 8950) return enRole_Chance;
	else if (slot <= 9590) return enRole_Chery;
	else if (slot <= 9672) return enRole_Strong_chery;
	else if (slot <= 9676) return enRole_GOD_chery;
	else if (slot <= 19760) return enRole_useless;
	else if (slot <= 25000) return enRole_Bell;
	else return enRole_Hazure;

}

void Random::RotateReel(int reelNum)
{
	if (isStopReel[reelNum]) { return; }

	changeSpritetimer += g_gameTime->GetFrameDeltaTime();
	if (changeSpritetimer > 0.1f) {
		symbolIndex = (symbolIndex + 1) % enRole_Num;
		changeSpritetimer = 0.0f;
	}
	std::string path = GetTexturePath(reelNum, symbolIndex);
	reelRender[reelNum].Init(path.c_str(), 150.0f, 200.0f);
	reelRender[reelNum].Update();
}

void Random::Resultview()
{
	GameOver* gameOver = NewGO<GameOver>(0, "gameover");
	DeleteGO(this);
}




void Random::Render(RenderContext& rc)
{
	slotRender.Draw(rc);

	for (int i = 0; i < reelCount; ++i)
	{
		reelRender[i].Draw(rc);
	}
}

std::string Random::GetTexturePath(int reelNum,int spriteNum)
{
	return m_spriteFilePath + fileNameOfFirstReel[reelNum][spriteNum] + m_spriteExtension;
}