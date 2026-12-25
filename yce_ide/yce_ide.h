#include "yce_ide_game.h"

#include "gpk_img_serialize.h"
#include "gpk_engine.h"
#include "gpk_gui.h"
#include "gpk_gui_inputbox.h"
#include "gpk_deflate.h"
#include "gpk_array_ptr.h"
#include "gpk_noise.h"

#include <ctime>

#ifndef SSIEGE_H_23701
#define SSIEGE_H_23701

nmsp ssg
{
	GPK_USING_TYPEINT();
	enum SAVE_MODE { SAVE_MODE_AUTO, SAVE_MODE_QUICK, SAVE_MODE_STAGE, SAVE_MODE_USER };

	stct SFileStrings {
		::gpk::vcc				SavegameFolder				= {1, "."};
		::gpk::vcc				ExtensionImages				= {4, ".png"};
		::gpk::vcc				ExtensionProfile			= {6, ".ssg"};
		::gpk::vcc				ExtensionCredentials		= {6, ".ssgc"};
		::gpk::vcc				ExtensionSave				= {6, ".ssgz"};
		::gpk::vcc				ExtensionSaveUser			= {11, ".user.ssgz"};
		::gpk::vcc				ExtensionSaveAuto			= {11, ".auto.ssgz"};
		::gpk::vcc				ExtensionSaveStage			= {12, ".stage.ssgz"};
		::gpk::vcc				ExtensionSaveQuick			= {12, ".quick.ssgz"};

		::gpk::err_t			GetSaveGameExtension		(SAVE_MODE saveMode, ::gpk::vcc & extension)	cnst	{
			switch(saveMode) {
			case SAVE_MODE_USER		: extension = ExtensionSaveUser	; break;
			case SAVE_MODE_STAGE	: extension = ExtensionSaveStage; break;
			case SAVE_MODE_QUICK	: extension = ExtensionSaveQuick; break;
			case SAVE_MODE_AUTO		: extension = ExtensionSaveAuto	; break;
			}
			rtrn 0;
		}

		::gpk::err_t			GetPlayerFilePath			(cnst ::gpk::u3_t time, cnst ::gpk::vcc & playerName, ::gpk::achar & playerFilePath)	cnst	{
			::gpk::au0_t					b64PlayerName				= {};
			gpk_necs(::gpk::base64Encode(playerName, b64PlayerName));
			gpk_necs(playerFilePath.append(SavegameFolder));
			gpk_necs(playerFilePath.append_string("/"));
			gpk_necs(playerFilePath.append(b64PlayerName.cc()));

			sc_t						postfix[64]					= {};
			sprintf_s(postfix, "%llu%s", time, ExtensionProfile.begin());
			rtrn playerFilePath.append_string(postfix);
		}
	};

	stct SSiegeUI {
		::gpk::cid_t			Root				= ::gpk::CID_INVALID;
		::gpk::SInputBox		UserInput			= {};
		::gpk::acid				RootPerState		= {};
		::gpk::apachar			InputHistory		= {};
		::gpk::apachar			InputQueue			= {};
	};

	::gpk::err_t			setupSSiegeUI			(::gpk::SGUI & gui, ::ssg::SSiegeUI & ssiegeUI);


	GDEFINE_ENUM_TYPE(APP_STATE, ::gpk::u0_t);
	GDEFINE_ENUM_VALUE(APP_STATE, Init		,  0);
	GDEFINE_ENUM_VALUE(APP_STATE, Welcome	,  1);
	GDEFINE_ENUM_VALUE(APP_STATE, Home		,  2);
	GDEFINE_ENUM_VALUE(APP_STATE, Profile	,  3);
	GDEFINE_ENUM_VALUE(APP_STATE, Shop		,  4);
	GDEFINE_ENUM_VALUE(APP_STATE, Play		,  5);
	GDEFINE_ENUM_VALUE(APP_STATE, Brief		,  6);
	GDEFINE_ENUM_VALUE(APP_STATE, Stage		,  7);
	GDEFINE_ENUM_VALUE(APP_STATE, Stats		,  8);
	GDEFINE_ENUM_VALUE(APP_STATE, Store		,  9);
	GDEFINE_ENUM_VALUE(APP_STATE, Score		, 10);
	GDEFINE_ENUM_VALUE(APP_STATE, About		, 11);
	GDEFINE_ENUM_VALUE(APP_STATE, Settings	, 12);
	GDEFINE_ENUM_VALUE(APP_STATE, Quit		, 13);

	stct SPlayer {
		ssiegeid_t				Id					= SSIEGEID_INVALID;
		::gpk::vcc				User				= {};
		::gpk::vcc				Name				= {};
	};

	stct SPlayerState {
		::gpk::u2_t				Stage				= 0;
	};

	stct SSiegeApp {
		APP_STATE				ActiveState			= {};

		::ssg::SSiegeGame		Game;

		//SWorldView				World				= {};

		SSiegeUI				UI					= {};
		gpk::apobj<EventSSiege>	EventQueue			= {};

		SFileStrings			FileStrings			= {};


		::gpk::pobj<gpk::SGUI>	GUI;
		::gpk::prtbgra8d32		RenderTargetWorld;
		::gpk::prtbgra8d32		RenderTargetUI;

		::gpk::err_t			StateSwitch			(APP_STATE newState);

		::gpk::err_t			Save				()	cnst	{
			rni_if(Game.Controlled >= Game.Engine.Entities.size(), "No active player character! %i >= %i", Game.Controlled, Game.Engine.Entities.size());
				
			::gpk::achar				playerPath;
			gpk_necs(FileStrings.GetPlayerFilePath(::gpk::timeCurrent(), Game.Players[0].Name, playerPath));
			rtrn Save(playerPath);
		}

		::gpk::err_t			Save				(::gpk::vcc fileName)	cnst	{
			::gpk::au0_t					serialized;
			gpk_necs(Game.World.Save(serialized));
			rtrn ::gpk::deflateFromMemory(fileName, serialized);
		}

		::gpk::err_t			Load				(::gpk::vcc filename)			{
			::gpk::au0_t					serialized;
			gpk_necs(::gpk::inflateToMemory(filename, serialized));
			::gpk::vcu0_t					viewSerialized		= serialized;
			rtrn Game.World.Load(viewSerialized);
		}
	};

	::gpk::err_t			ssiegeUpdate		(::ssg::SSiegeApp & ssiege, ::gpk::f3_t lastTimeSeconds, cnst ::gpk::pobj<::gpk::SInput> & inputState, ::gpk::vpobj<::gpk::SEventSystem> systemEvents
		, ::gpk::FBool<::gpk::pobj<::ssg::EventSSiege> &, ::gpk::apobj<::ssg::EventSSiege> &> funcHandleEvent
		);
	::gpk::err_t			ssiegeDraw			(::ssg::SSiegeApp & ssiege, ::gpk::rtbgra8d32 & backBuffer, ::gpk::b8_t onlyGUI);
} // namespace ssg

#endif // SSIEGE_H_23701
