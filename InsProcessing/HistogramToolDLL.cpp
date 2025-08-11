#include"pch.h"
#include"HistogramTool.h"
#include"LicenseChecker.h"





extern "C" DLL_API RUNTYPE CreateHistogramToolInstance(HistogramTool *& histogramtool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	histogramtool = new HistogramTool();
	//
	return res;
}




extern "C" DLL_API void DestroyHistogramToolInstance(HistogramTool *histogramtool) {
	if (histogramtool != nullptr) {
		delete histogramtool;
	}
	histogramtool = nullptr;
}




extern "C" DLL_API bool HistogramTool_mask(HistogramTool *histogramtool, ccInsImage ImageInput, double& maxGrayval, double& minGrayval,
	double& sumGrayval, double& meanGrayval, double& medianGrayval, double& matrixNorm,
	double& squareDeviation, double& standardDeviation, int *& grayvalCount,
	double *& accumulativetotalPercent, int& maplength) {
	//
	cv::Mat matimage = transMyImagetoMat(ImageInput);
	maplength = 0;
	//
	int* map_V;
	vector<int> grayvalCount_V;
	vector<double> accumulativetotalPercent_V;



	bool flag1;
	if (matimage.type() == CV_8UC1) {
		flag1 = histogramtool->RunHistogram_8grey(matimage,  map_V);
		flag1 = histogramtool->CalcHistogramInformations_8grey(map_V, maxGrayval, minGrayval,
			sumGrayval, meanGrayval, medianGrayval, matrixNorm,
			squareDeviation, standardDeviation, grayvalCount_V, accumulativetotalPercent_V);
	}
	else {
		flag1 = histogramtool->RunHistogram_16grey(matimage,  map_V);
		flag1 = histogramtool->CalcHistogramInformations_16grey(map_V, maxGrayval, minGrayval,
			sumGrayval, meanGrayval, medianGrayval, matrixNorm,
			squareDeviation, standardDeviation, grayvalCount_V, accumulativetotalPercent_V);
	}

	//
	if (map_V!=nullptr) {
		free(map_V);
	}
	map_V = nullptr;
	//
	if (flag1 == 1) {
		maplength = grayvalCount_V.size();
		//
		grayvalCount = new int[maplength];
		accumulativetotalPercent = new double[maplength];
		for (int i = 0; i < maplength; i++) {
			grayvalCount[i] = grayvalCount_V[i];
			accumulativetotalPercent[i] = accumulativetotalPercent_V[i];
		}
		return true;
	}
	return false;
}







extern "C" DLL_API bool HistogramTool_nomask(HistogramTool *histogramtool, ccInsImage ImageInput, double& maxGrayval, double& minGrayval,
	double& sumGrayval, double& meanGrayval, double& medianGrayval, double& matrixNorm,
	double& squareDeviation, double& standardDeviation, int *& grayvalCount,
	double *& accumulativetotalPercent, int& maplength) {
	//
	cv::Mat matimage = transMyImagetoMat(ImageInput);
	maplength = 0;
	//

	int* map_V;
	vector<int> grayvalCount_V;
	vector<double> accumulativetotalPercent_V;
	bool flag1;
	if (matimage.type() == CV_8UC1) {
		flag1 = histogramtool->RunHistogram_8grey_nomask(matimage, map_V);
		flag1 = histogramtool->CalcHistogramInformations_8grey(map_V, maxGrayval, minGrayval,
			sumGrayval, meanGrayval, medianGrayval, matrixNorm,
			squareDeviation, standardDeviation, grayvalCount_V, accumulativetotalPercent_V);
	}
	else {
		flag1 = histogramtool->RunHistogram_16grey_nomask(matimage, map_V);
		flag1 = histogramtool->CalcHistogramInformations_16grey(map_V, maxGrayval, minGrayval,
			sumGrayval, meanGrayval, medianGrayval, matrixNorm,
			squareDeviation, standardDeviation, grayvalCount_V, accumulativetotalPercent_V);
	}


	//
	if (map_V != nullptr) {
		free(map_V);
	}
	map_V = nullptr;
	//


	if (flag1 == 1) {
		maplength = grayvalCount_V.size();
		//
		grayvalCount = new int[maplength];
		accumulativetotalPercent = new double[accumulativetotalPercent_V.size()];
		for (int i = 0; i < maplength; i++) {
			grayvalCount[i] = grayvalCount_V[i];
			accumulativetotalPercent[i] = accumulativetotalPercent_V[i];
		}
		return true;
	}

	return false;
}





//[histogram]单独计算某些特征
extern "C" DLL_API bool CalcHistogram_Mean_mask(HistogramTool *histogramtool, ccInsImage ImageInput, double& meanGrayval) {
	cv::Mat matimage = transMyImagetoMat(ImageInput);
	//
	bool flag1;
	if (matimage.type() == CV_8UC1) {
		flag1 = histogramtool->CalcHistogram_Mean_8grey(matimage,  meanGrayval);
	}
	else {
		flag1 = histogramtool->CalcHistogram_Mean_16grey(matimage, meanGrayval);
	}
	//
	return flag1;
}





extern "C" DLL_API bool CalcHistogram_Mean_nomask(HistogramTool *histogramtool, ccInsImage ImageInput, double& meanGrayval) {
	cv::Mat matimage = transMyImagetoMat(ImageInput);
	//
	bool flag1;
	if (matimage.type() == CV_8UC1) {
		flag1 = histogramtool->CalcHistogram_Mean_8grey_nomask(matimage, meanGrayval);
	}
	else {
		flag1 = histogramtool->CalcHistogram_Mean_16grey_nomask(matimage, meanGrayval);
	}

	//
	return flag1;
}





extern "C" DLL_API bool CalcHistogram_Minmax_mask(HistogramTool *histogramtool, ccInsImage ImageInput, double& maxGrayval, double& minGrayval) {
	cv::Mat matimage = transMyImagetoMat(ImageInput);
	//
	bool flag1;
	if (matimage.type() == CV_8UC1) {
		flag1 = histogramtool->CalcHistogram_Minmax_8grey(matimage, maxGrayval, minGrayval);
	}
	else {
		flag1 = histogramtool->CalcHistogram_Minmax_16grey(matimage, maxGrayval, minGrayval);
	}
	//
	return flag1;
}







extern "C" DLL_API bool CalcHistogram_Minmax_nomask(HistogramTool *histogramtool, ccInsImage ImageInput, double& maxGrayval, double& minGrayval) {
	cv::Mat matimage = transMyImagetoMat(ImageInput);
	//
	bool flag1;
	if (matimage.type() == CV_8UC1) {
		flag1 = histogramtool->CalcHistogram_Minmax_8grey_nomask(matimage, maxGrayval, minGrayval);
	}
	else {
		flag1 = histogramtool->CalcHistogram_Minmax_16grey_nomask(matimage, maxGrayval, minGrayval);
	}
	//
	return flag1;
}






extern "C" DLL_API bool CalcHistogram_Pixelnums_mask(HistogramTool *histogramtool, ccInsImage ImageInput, int& pixelnums) {
	cv::Mat matimage = transMyImagetoMat(ImageInput);
	//
	bool flag1 = histogramtool->CalcHistogram_Pixelnums(matimage,  pixelnums);
	//
	return flag1;
}






extern "C" DLL_API bool CalcHistogram_Pixelnums_nomask(HistogramTool *histogramtool, ccInsImage ImageInput,  int& pixelnums) {
	cv::Mat matimage = transMyImagetoMat(ImageInput);
	//
	bool flag1 = histogramtool->CalcHistogram_Pixelnums_nomask(matimage, pixelnums);
	//
	return flag1;
}




