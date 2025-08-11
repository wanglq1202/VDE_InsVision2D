# include"SurfaceFX_base.h"








class SurfaceFX_Calibration:public SurfaceFX_Base{
public:
	bool setParameters(vector<float>& Slants_, vector<float>& Tilts_, ParametersSurfaceFx params);
	int Run_PhotomMetric_Stereo(float*Albedo, float* NormalX, float* NormalY, float* NormalZ);
private:
	vector<float> Slants = { DEG2RAD(45),DEG2RAD(45),DEG2RAD(45),DEG2RAD(45) };
	vector<float> Tilts = { DEG2RAD(0),DEG2RAD(90),DEG2RAD(180),DEG2RAD(270) };
public:
	int Run(cv::Mat& outMat_Albedomap, cv::Mat& outMat_Derivatemap, cv::Mat& outMat_DerivatemapAbs, cv::Mat& outMat_NormalX, cv::Mat& outMat_NormalY, cv::Mat& outMat_NormalZ, cv::Mat& outMat_NormalMix, cv::Mat& outMat_Heightmap);

};