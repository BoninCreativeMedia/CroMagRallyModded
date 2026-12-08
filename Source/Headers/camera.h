//
// camera.h
//

enum
{
	CAMERA_MODE_NORMAL1 = 0,
	CAMERA_MODE_NORMAL2 = 1,
	CAMERA_MODE_NORMAL3 = 2,
	CAMERA_MODE_FIRSTPERSON = 3,
	
	NUM_CAMERA_MODES,
	
	CAMERA_MODE_FREECAM = 4
};

OGLPoint3D freecam_point;

void InitCameras(void);
void SetDefaultCameraModeForAllPlayers(void);
void UpdateCameras(Boolean priming, Boolean forceRefreshMode);
void DrawLensFlare(void);
