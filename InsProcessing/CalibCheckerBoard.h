#include <iostream>

using namespace std;
#ifdef INS2DKERNELV1_EXPORTS
#define INS_API __declspec(dllexport)
#else
#define INS_API __declspec(dllimport)
#endif

enum  CalibationMode
{
	Linear = 0,
	Perspective = 1
};

enum  CalibCalibrationFiducialationMode
{
	DataMatrix = 0,
	None = 1
};

INS_API struct  CornerPoints
{
	double PixelX;
	double PixelY;
	double PhysX;
	double PhysY;
};



INS_API CornerPoints* InsCalibCheckerBoardTrain(unsigned char *Image, int Stride, int Width, int Height, int CalibateX, int CalibateY, double FindCornerScoreParam, CalibationMode CalibationMode, CalibCalibrationFiducialationMode CalibrationFiducial, double &e00, double &e01, double &e10, double &e11, double &e02, double &e12, double &Rms, int& CornerNum);

INS_API void DisposeCornce(CornerPoints* Points);
