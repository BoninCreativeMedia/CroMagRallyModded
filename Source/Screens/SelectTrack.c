/****************************/
/*   	SELECT TRACK.C 	    */
/* By Brian Greenstone      */
/* (c)2000 Pangea Software  */
/* (c)2022 Iliyas Jorio     */
/****************************/


/****************************/
/*    EXTERNALS             */
/****************************/

#include "game.h"


/****************************/
/*    PROTOTYPES            */
/****************************/

static void SetupTrackSelectScreen(void);
static Boolean DoTrackSelectControls(void);
static void MakeTrackName(void);
static void UpdateSelectedTrack(void);


/****************************/
/*    CONSTANTS             */
/****************************/


enum
{
	TRACKSELECT_SObjType__NULL = 0,

	TRACKSELECT_SObjType__Level0,			// stone age
	TRACKSELECT_SObjType__Level1,
	TRACKSELECT_SObjType__Level2,

	TRACKSELECT_SObjType__Level3,			// bronze age
	TRACKSELECT_SObjType__Level4,
	TRACKSELECT_SObjType__Level5,

	TRACKSELECT_SObjType__Level6,			// iron age
	TRACKSELECT_SObjType__Level7,
	TRACKSELECT_SObjType__Level8,

	TRACKSELECT_SObjType__Arena0,			// stone henge
	TRACKSELECT_SObjType__Arena1,
	TRACKSELECT_SObjType__Arena2,			// aztec
	TRACKSELECT_SObjType__Arena3,			// maze
	TRACKSELECT_SObjType__Arena4,
	TRACKSELECT_SObjType__Arena5,
	TRACKSELECT_SObjType__Arena6,
	TRACKSELECT_SObjType__Arena7
};


#define	LEFT_ARROW_X	-208
#define RIGHT_ARROW_X	208
#define	ARROW_Y			0
#define	PADLOCK_Y		-32
#define	ARROW_SCALE		.5

#define	LEVEL_IMAGE_X		0
#define	LEVEL_IMAGE_Y		-5
#define	LEVEL_IMAGE_SCALE	.58

#define	NUM_PRACTICE_TRACKS		9
#define	NUM_BATTLE_TRACKS		8
#define NUM_TOTAL_TRACKS		17

/*********************/
/*    VARIABLES      */
/*********************/

static int		gSelectedTrackIndex;
static ObjNode	*gTrackImageIcon = nil;
static ObjNode	*gTrackName = nil;
static ObjNode	*gTrackLeftArrow = nil;
static ObjNode	*gTrackRightArrow = nil;
static ObjNode	*gTrackPadlock = nil;

static	short	gNumTracksInSelection;
static 	short	gBaseTrack;

const short gNumTracksUnlocked[] = {3,6,9,9};



/******************** IS SELECTED TRACK LOCKED ***********************/

static Boolean IsSelectedTrackLocked(void)
{
	if (gGameMode == GAME_MODE_PRACTICE)
	{
		short highestUnlocked = gNumTracksUnlocked[GetNumAgesCompleted()] - 1;
		return gSelectedTrackIndex > highestUnlocked;
	}
	else
	{
		return false;
	}
}


/********************** SELECT PRACTICE TRACK **************************/
//
// Return true if user wants to back up a menu
//

Boolean SelectSingleTrack(void)
{
	SetupTrackSelectScreen();
	MakeFadeEvent(true);


				/*************/
				/* MAIN LOOP */
				/*************/

	CalcFramesPerSecond();
	ReadKeyboard();

	while(true)
	{
			/* SEE IF MAKE SELECTION */

		if (DoTrackSelectControls())
			break;


			/**************/
			/* DRAW STUFF */
			/**************/

		CalcFramesPerSecond();
		ReadKeyboard();
		MoveObjects();
		OGL_DrawScene(DrawObjects);
	}


			/***********/
			/* CLEANUP */
			/***********/

	OGL_FadeOutScene(DrawObjects, NULL);

	DeleteAllObjects();
	DisposeSpriteGroup(SPRITE_GROUP_TRACKSELECTSCREEN);
	OGL_DisposeGameView();

	if (gSelectedTrackIndex == -1)								// see if bail
		return(true);

		/* CONVERT THE INDEX INTO A GLOGAL TRACK NUMBER */

	gTrackNum = gBaseTrack + gSelectedTrackIndex;				// set global track # to play
	return(false);
}


/********************* SETUP TRACKSELECT SCREEN **********************/

static void SetupTrackSelectScreen(void)
{
OGLSetupInputType	viewDef;


	gSelectedTrackIndex = 0;
	gTrackName = nil;


			/**************/
			/* SETUP VIEW */
			/**************/

	OGL_NewViewDef(&viewDef);
	viewDef.view.pillarboxRatio	= PILLARBOX_RATIO_4_3;
	viewDef.view.clearColor 		= (OGLColorRGBA) {.76f, .61f, .45f, 1.0f};
	OGL_SetupGameView(&viewDef);



				/************/
				/* LOAD ART */
				/************/

			/* MAKE BACKGROUND PICTURE OBJECT */

	MakeBackgroundPictureObject(":Images:TrackSelectScreen.png");

			/* LOAD SPRITES */

	bool allowAllTracks = gGameModeIsForCPUs;
	
	// allows practice modes to extend all the way to battle-exclusive tracks
	if(allowAllTracks){
		gNumTracksInSelection = NUM_TOTAL_TRACKS;
		gBaseTrack = 0;
		LoadSpriteGroup(SPRITE_GROUP_TRACKSELECTSCREEN, "trackselectsp", 0);
	}
	else{
		switch(gGameMode)
		{
			case	GAME_MODE_PRACTICE:
			case	GAME_MODE_MULTIPLAYERRACE:
					gNumTracksInSelection = NUM_PRACTICE_TRACKS;
					gBaseTrack = 0;
					LoadSpriteGroup(SPRITE_GROUP_TRACKSELECTSCREEN, "trackselectsp", 0);
					break;
			default:
					gNumTracksInSelection = NUM_BATTLE_TRACKS;
					gBaseTrack = 9;
					LoadSpriteGroup(SPRITE_GROUP_TRACKSELECTSCREEN, "trackselectmp", 0);
		}
	}

	LoadSpriteGroup(SPRITE_GROUP_MAINMENU, "menus", 0);



			/*****************/
			/* BUILD OBJECTS */
			/*****************/

			/* TRACK IMAGE */

	{
		NewObjectDefinitionType def =
		{
			.group = SPRITE_GROUP_TRACKSELECTSCREEN,
			.type = TRACKSELECT_SObjType__Level0 + gBaseTrack + gSelectedTrackIndex,
			.coord = { LEVEL_IMAGE_X, LEVEL_IMAGE_Y, 0 },
			.slot = BGPIC_SLOT-1,
			.moveCall = nil,
			.scale = LEVEL_IMAGE_SCALE,
		};

		gTrackImageIcon = MakeSpriteObject(&def);
	}

	{
		NewObjectDefinitionType def =
		{
			.group = SPRITE_GROUP_MAINMENU,
			.type = MENUS_SObjType_LeftArrow,
			.coord = { LEFT_ARROW_X, ARROW_Y, 0 },
			.slot = SPRITE_SLOT,
			.scale = ARROW_SCALE,
		};
		gTrackLeftArrow = MakeSpriteObject(&def);

		def.type = MENUS_SObjType_RightArrow;
		def.coord.x = RIGHT_ARROW_X;
		gTrackRightArrow = MakeSpriteObject(&def);
	}

	{
		NewObjectDefinitionType def =
		{
			.group = SPRITE_GROUP_MAINMENU,
			.type = MENUS_SObjType_Padlock,
			.coord = { 0, PADLOCK_Y, 0 },
			.slot = SPRITE_SLOT,
			.scale = ARROW_SCALE,
		};
		gTrackPadlock = MakeSpriteObject(&def);
	}



			/* TRACK NAME */

	UpdateSelectedTrack();
}

/******************** MAKE TRACK NAME ************************/

static void MakeTrackName(void)
{
	if (gTrackName)
	{
		DeleteObject(gTrackName);
		gTrackName = nil;
	}


	float record = 0;
	bool hasRecord = false;

	if (gBaseTrack == 0) // race
	{
		record = SumLapTimes(gScoreboard.records[gSelectedTrackIndex][0].lapTimes);
		hasRecord = record > 0.1f;
	}

	NewObjectDefinitionType def =
	{
		.coord		= {0, hasRecord? -180: -168, 0},
		.scale		= .7,
		.slot		= SPRITE_SLOT,
	};

	switch(gGameMode)
	{
		case	GAME_MODE_PRACTICE:
		case	GAME_MODE_MULTIPLAYERRACE:
				gTrackName = TextMesh_New(Localize(STR_LEVEL_1 + gSelectedTrackIndex), kTextMeshAlignCenter, &def);
				break;

		default:
			if(gGameModeIsForCPUs){ // must be in cpu-supported battle mode (or other cpu-supported multiplayer mode)
				// if the selected track is somehow out of bounds positively, show 'CUSTOM MAP' instead of a track name
				// so for instance: if a file that somehow added a map worked, it should be put at the end of the track list, and would be labelled: 'CUSTOM MAP'
				// Dec 2026: as of this date, no known method to actually add a map exists
				if(gSelectedTrackIndex > TRACKSELECT_SObjType__Arena7){
					gTrackName = TextMesh_New(Localize(STR_CUSTOM_MAP), kTextMeshAlignCenter, &def);
				}
				else{ // default behavior
					gTrackName = TextMesh_New(Localize(STR_LEVEL_1 + gSelectedTrackIndex), kTextMeshAlignCenter, &def);
				}
				// although not a good way to load sprites, this fixes the issue of only having one kind of atlas loaded in at one time
				// the menu will display the singleplayer tracks until atlantis is passed, then load the multiplayer tracks, and reload singleplayer tracks again if moved back to atlantis or lower
				if(gSelectedTrackIndex > TRACKSELECT_SObjType__Level7){ // atlantis is passed
					LoadSpriteGroup(SPRITE_GROUP_TRACKSELECTSCREEN, "trackselectmp", 0); // load the multiplayer track sprite atlas
				}
				else{
					LoadSpriteGroup(SPRITE_GROUP_TRACKSELECTSCREEN, "trackselectsp", 0); // load the singleplayer track sprite atlas
				}
			}
			else{
				gTrackName = TextMesh_New(Localize(STR_MPLEVEL_1 + gSelectedTrackIndex), kTextMeshAlignCenter, &def); // show the track name for non-cpu multiplayer modes
			}
	}


			/* MAKE SUBTITLE */

	def.coord.y = 60;
	def.scale = .25f;
	def.slot++;

	if (IsSelectedTrackLocked())
	{
		ObjNode *subtitle = NULL;

		switch (gSelectedTrackIndex / TRACKS_PER_AGE)
		{
			case BRONZE_AGE:
				subtitle = TextMesh_New(Localize(STR_COMPLETE_STONE_AGE_TO_UNLOCK_TRACK), 0, &def);
				AppendNodeToChain(gTrackName, subtitle);
				break;

			case IRON_AGE:
				subtitle = TextMesh_New(Localize(STR_COMPLETE_BRONZE_AGE_TO_UNLOCK_TRACK), 0, &def);
				AppendNodeToChain(gTrackName, subtitle);
				break;
		}
	}


	if (hasRecord)
	{
		def.coord.y = -150;
		def.slot++;

		char bestTimeStr[64];
		snprintf(bestTimeStr, sizeof(bestTimeStr), "%s: %s", Localize(STR_BEST_TIME), FormatRaceTime(record));

		ObjNode* bestTime = TextMesh_New(bestTimeStr, 0, &def);
		AppendNodeToChain(gTrackName, bestTime);
	}
}



static void UpdateSelectedTrack(void)
{
		/* SET TRACK SCREENSHOT */

	ModifySpriteObjectFrame(gTrackImageIcon, TRACKSELECT_SObjType__Level0 + gBaseTrack + gSelectedTrackIndex);

		/* MAKE TRACK NAME */

	MakeTrackName();

		/* SHOW/HIDE ARROWS, PADLOCK */

	SetObjectVisible(gTrackLeftArrow,	gSelectedTrackIndex > 0);
	SetObjectVisible(gTrackRightArrow,	gSelectedTrackIndex < (gNumTracksInSelection - 1));
	SetObjectVisible(gTrackPadlock,		IsSelectedTrackLocked());
}




/***************** DO TRACKSELECT CONTROLS *******************/

static Boolean DoTrackSelectControls(void)
{
		/* SEE IF ABORT */

	if (GetNewNeedStateAnyP(kNeed_UIBack))
	{
		gSelectedTrackIndex = -1;
		return(true);
	}

		/* SEE IF SELECT THIS ONE */

	if (GetNewNeedStateAnyP(kNeed_UIConfirm))
	{
		if (IsSelectedTrackLocked())
		{
			PlayEffect(EFFECT_BADSELECT);
			MakeTwitch(gTrackPadlock, kTwitchPreset_PadlockWiggle);
		}
		else
		{
			PlayEffect_Parms(EFFECT_SELECTCLICK, FULL_CHANNEL_VOLUME, FULL_CHANNEL_VOLUME, NORMAL_CHANNEL_RATE * 2/3);
			return(true);
		}
	}
	else
	if (IsCheatKeyComboDown())
	{
		PlayEffect(EFFECT_ROMANCANDLE_LAUNCH);
		return true;
	}


		/* SEE IF CHANGE SELECTION */

	if (GetNewNeedStateAnyP(kNeed_UILeft) && (gSelectedTrackIndex > 0))
	{
		gSelectedTrackIndex--;
		PlayEffect(EFFECT_SELECTCLICK);
		UpdateSelectedTrack();
		MakeTwitch(gTrackLeftArrow, kTwitchPreset_DisplaceLTR);
		MakeTwitch(gTrackImageIcon, kTwitchPreset_SlideshowRTL);
		MakeTwitch(gTrackName, kTwitchPreset_DisplaceRTL);
	}
	else
	if (GetNewNeedStateAnyP(kNeed_UIRight) && (gSelectedTrackIndex < (gNumTracksInSelection-1)))
	{
		gSelectedTrackIndex++;
		PlayEffect(EFFECT_SELECTCLICK);
		UpdateSelectedTrack();
		MakeTwitch(gTrackRightArrow, kTwitchPreset_DisplaceRTL);
		MakeTwitch(gTrackImageIcon, kTwitchPreset_SlideshowLTR);
		MakeTwitch(gTrackName, kTwitchPreset_DisplaceLTR);
	}

	return(false);
}
