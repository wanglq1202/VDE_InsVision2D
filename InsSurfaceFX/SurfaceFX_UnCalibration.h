# include"SurfaceFX_base.h"




class SurfaceFX_UnCalibration:public SurfaceFX_Base {
public:
	int  Run_PhotomMetric_Stereo(float*Albedo, float* NormalX, float* NormalY, float* NormalZ);
	bool setParameters( ParametersSurfaceFx params);
public:
	int Run(cv::Mat& outMat_Albedomap, cv::Mat& outMat_Derivatemap, cv::Mat& outMat_DerivatemapAbs, cv::Mat& outMat_NormalX, cv::Mat& outMat_NormalY, cv::Mat& outMat_NormalZ, cv::Mat& outMat_NormalMix, cv::Mat& outMat_Heightmap);

};



