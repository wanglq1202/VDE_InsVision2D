#include"pch.h"
#include"SurfaceFX_Calibration.h"
#include"SurfaceFX_UnCalibration.h"
#include"SurfaceFX_base.h"
#include"LicenseChecker.h"


#ifdef INSSURFACEFX_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define SurfaceFXDLL_API __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define SurfaceFXDLL_API __declspec(dllimport)  // 同上
#endif



///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////【1】需要标定光源的SurfaceFX
extern "C" SurfaceFXDLL_API RUNTYPE CreateSurfaceFXCalibrationInstance(SurfaceFX_Calibration *& surfacefx)
{


	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	surfacefx = new SurfaceFX_Calibration();

	return res;
}

extern "C" SurfaceFXDLL_API void DestroySurfaceFXCalibrationInstance(SurfaceFX_Calibration * surfacefx)
{
	if (surfacefx != NULL)
		delete surfacefx;
}

extern "C" SurfaceFXDLL_API void InitialSurfaceFXCalibrationImage(SurfaceFX_Calibration * surfacefx) {
	surfacefx->initialization();
}

extern "C" SurfaceFXDLL_API int AddSurfaceFXCalibrationImage(SurfaceFX_Calibration * surfacefx, ccInsImage image)
{
	return surfacefx->build_images(image);
}

extern "C" SurfaceFXDLL_API int ClearSurfaceFXCalibrationImage(SurfaceFX_Calibration * surfacefx)
{
	surfacefx->currentimageindex = 0;
	return true;
}

extern "C" SurfaceFXDLL_API void ReleaseSurfaceFXCalibrationImage(SurfaceFX_Calibration * surfacefx) {
	surfacefx->release();
}

extern "C" SurfaceFXDLL_API int SetSurfaceFXCalibrationParameters(SurfaceFX_Calibration * surfacefx,double*  Slants_, double*  Tilts_,int STLength, ParametersSurfaceFx params) {
	vector<float> Slants_V, Tilts_V;
	for (int i = 0; i < STLength;i++) {
		Slants_V.push_back((Slants_[i]));   //RAD2DEG
		Tilts_V.push_back((Tilts_[i]));     //RAD2DEG
	}
	return surfacefx->setParameters(Slants_V, Tilts_V, params);

}

extern "C" SurfaceFXDLL_API int RunSurfaceFXCalibration(SurfaceFX_Calibration * surfacefx, cv::Mat* outMat_Albedomap, cv::Mat* outMat_Derivatemap, cv::Mat* outMat_DerivatemapAbs, cv::Mat* outMat_NormalX, cv::Mat* outMat_NormalY, cv::Mat* outMat_NormalZ, cv::Mat* outMat_NormalMix, cv::Mat* outMat_Heightmap) {
	auto& Albedomap = *outMat_Albedomap;
	auto& Derivatemap = *outMat_Derivatemap;
	auto& DerivatemapAbs = *outMat_DerivatemapAbs;
	auto& NormalX = *outMat_NormalX;
	auto& NormalY = *outMat_NormalY;
	auto& NormalZ = *outMat_NormalZ;
	auto& NormalMix = *outMat_NormalMix;
	auto& Heightmap = *outMat_Heightmap;
	////
	cv::Mat Albedomap0, Derivatemap0, DerivatemapAbs0, NormalX0, NormalY0, NormalZ0, NormalMix0, Heightmap0;
	int flag = surfacefx->Run(Albedomap0, Derivatemap0, DerivatemapAbs0, NormalX0, NormalY0, NormalZ0, NormalMix0, Heightmap0);
	//
	Albedomap = Albedomap0.clone();
	Derivatemap = Derivatemap0.clone();
	DerivatemapAbs = DerivatemapAbs0.clone();
	NormalX = NormalX0.clone();
	NormalY = NormalY0.clone();
	NormalZ = NormalZ0.clone();
	NormalMix = NormalMix0.clone();
	Heightmap = Heightmap0.clone();
	//
	//return  flag;


	return 1;
}





///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////【2】不需要标定光源的SurfaceFX

extern "C" SurfaceFXDLL_API RUNTYPE CreateSurfaceFXUnCalibrationInstance(SurfaceFX_UnCalibration *& surfacefx)
{
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	surfacefx = new SurfaceFX_UnCalibration();
	return res;
}


extern "C" SurfaceFXDLL_API void DestroySurfaceFXUnCalibrationInstance(SurfaceFX_UnCalibration* surfacefx)
{
	if (surfacefx != NULL)
		delete surfacefx;
}


extern "C" SurfaceFXDLL_API void InitialSurfaceFXUnCalibrationImage(SurfaceFX_UnCalibration * surfacefx) {
	surfacefx->initialization();
}


extern "C" SurfaceFXDLL_API int AddSurfaceFXUnCalibrationImage(SurfaceFX_Calibration * surfacefx, ccInsImage image)
{
	return surfacefx->build_images(image);
}



extern "C" SurfaceFXDLL_API bool ClearSurfaceFXUnCalibrationImage(SurfaceFX_UnCalibration * surfacefx)
{
	surfacefx->currentimageindex = 0;
	return true;
}

extern "C" SurfaceFXDLL_API void ReleaseSurfaceFXUnCalibrationImage(SurfaceFX_UnCalibration * surfacefx) {
	surfacefx->release();
}


extern "C" SurfaceFXDLL_API bool SetSurfaceFXUnCalibrationParameters(SurfaceFX_UnCalibration * surfacefx, ParametersSurfaceFx params) {
	return surfacefx->setParameters(params);
}



extern "C" SurfaceFXDLL_API int RunSurfaceFXUnCalibration(SurfaceFX_UnCalibration * surfacefx, cv::Mat* outMat_Albedomap, cv::Mat* outMat_Derivatemap, cv::Mat* outMat_DerivatemapAbs, cv::Mat* outMat_NormalX, cv::Mat* outMat_NormalY, cv::Mat* outMat_NormalZ, cv::Mat* outMat_NormalMix, cv::Mat* outMat_Heightmap) {
	auto& Albedomap = *outMat_Albedomap;
	auto& Derivatemap = *outMat_Derivatemap;
	auto& DerivatemapAbs = *outMat_DerivatemapAbs;
	auto& NormalX = *outMat_NormalX;
	auto& NormalY = *outMat_NormalY;
	auto& NormalZ = *outMat_NormalZ;
	auto& NormalMix = *outMat_NormalMix;
	auto& Heightmap = *outMat_Heightmap;
	//
	cv::Mat Albedomap0, Derivatemap0, DerivatemapAbs0, NormalX0, NormalY0, NormalZ0, NormalMix0, Heightmap0;
	int flag = surfacefx->Run(Albedomap0, Derivatemap0, DerivatemapAbs0, NormalX0, NormalY0, NormalZ0, NormalMix0, Heightmap0);
	//
	Albedomap = Albedomap0.clone(); 
	Derivatemap = Derivatemap0.clone();
	DerivatemapAbs = DerivatemapAbs0.clone();
	NormalX = NormalX0.clone();
	NormalY = NormalY0.clone();
	NormalZ = NormalZ0.clone();
	NormalMix = NormalMix0.clone();
	Heightmap = Heightmap0.clone();
	//
	return  flag;
}

