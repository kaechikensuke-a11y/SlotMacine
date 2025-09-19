#pragma once
#include "sound/SoundSource.h"
enum EnRole
{
	enRole_GOD_chery,
	enRole_Strong_chery,
	enRole_Chery,
	enRole_Chance,
	enRole_Suika,
	enRole_Replay,
	enRole_Hazure,
	enRole_useless,
	enRole_Strong_Chance,
	enRole_Bell,
	enRole_Replay2,
	enRole_Num
};

enum EnSlotState
{
	enSlotState_Idle,
	enSlotState_LeftReelPush,
	enSlotState_CenterReelPush,
	enSlotState_RightReelPush,
	enSlotState_Result
};

namespace
{
	const int reelCount = 3;
}

class Random : public IGameObject
{
public:
	Random();
	~Random();

	void Render(RenderContext& rc);
	void Update();
	void ConfirmedResult(int reelNum, int symbolIndex);
	void RotateReel(int index);
	void Resultview();

	/// <summary>
	/// 抽選結果の計算。
	/// </summary>
	/// <returns>抽選結果。</returns>
	EnRole LotteryResult();
	std::string GetTexturePath(int reelNum, int spriteNum);
	int numberReel = 30;
	SoundSource* pushBGM;
	SoundSource* reelBGM;

private:
	SpriteRender m_realList[reelCount][enRole_Num];

	SpriteRender slotRender;
	SpriteRender m_suikaRender;
	SpriteRender m_suika2Render;
	SpriteRender m_suika3Render;
	SpriteRender m_chanceRender;
	SpriteRender m_cheryRender;
	SpriteRender m_chery2Render;
	SpriteRender m_strongcheryRender;
	SpriteRender m_vipRender;
	SpriteRender m_vip2Render;
	SpriteRender m_vip3Render;
	SpriteRender m_reprayRender;
	SpriteRender m_repray2Render;
	SpriteRender m_repray3Render;
	SpriteRender m_hazureRender;
	SpriteRender m_hazure2Render;
	SpriteRender m_uselessRender;
	SpriteRender m_repray4Render;
	SpriteRender m_slotRender;

private:
	EnRole m_currentRole = enRole_Hazure;
	EnSlotState m_state = enSlotState_Idle;
	bool isRoleDecided = false;

	//二次元配列を作ろう
	SpriteRender reelRender[reelCount];
	//現在の回転位置を管理するもの
	int reelManager[reelCount] = { 0,0,0 };

	float changeSpritetimer = 0.0f;
	int symbolIndex = 0;
	int m_stopReelIndex = 0;
	int result = 0;

	std::string m_reelFilePathList[enRole_Num] = {
	"repray.dds",
	"Assets/sprite/repray.dds"
	};

	bool isStopReel[reelCount];
};

