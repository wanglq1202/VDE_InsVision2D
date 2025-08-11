#include"pch.h"
#include "SearchMax.h"



//【1】创建模板（异步缩放）

//void SearchMax::CreateNccModel() {
//
//	double start = static_cast<double>(cv::getTickCount());
//
//
//	if (ImageTemplate.data == nullptr) {
//
//		this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//		return;
//	}
//	
//	if (ImageMask.size()!= ImageTemplate.size() || ImageMask.channels() != ImageTemplate.channels()) {
//		ImageMask = cv::Mat(ImageTemplate.size(), ImageTemplate.type(),255);
//
//	}
//	//判断是否需要自动计算各个参数
//	if (this->NumLevels_Train == auto_AscII) {
//		CountNumLevelsAuto();
//	}
//	if (this->AngleStep_Train == auto_AscII) {
//		CountAngelStepAuto();
//	}
//	if (this->ScaleRStep_Train == auto_AscII || this->ScaleCStep_Train == auto_AscII) {
//		CountScaleStepAuto();
//	}
//	//
//	this->Models.clear();
//	this->Masks.clear();
//	this->Models_Orig.clear();
//	this->Masks_Orig.clear();
//	this->Informations.clear();
//	cv::Mat ImageMaskThre;
//	if (this->ImageMask.data != nullptr && ImageMask.size() == ImageTemplate.size()) {
//		threshold(ImageMask, ImageMaskThre, 1, 1, cv::THRESH_BINARY);
//	}
//	else {
//		this->ImageMask = cv::Mat(ImageTemplate.size(), ImageTemplate.type(), 255);
//		threshold(ImageMask, ImageMaskThre, 1, 1, cv::THRESH_BINARY);
//	}
//	//
//	cv::Mat ImageTemplateDown;
//	PyrDown(ImageTemplate, ImageTemplateDown, NumLevels_Train);
//	Models.push_back(ImageTemplateDown);
//	Models_Orig.push_back(ImageTemplate);
//	//
//	cv::Mat ImageMaskDown;
//	PyrDown(ImageMaskThre, ImageMaskDown, NumLevels_Train);
//	Masks.push_back(ImageMaskDown);
//	Masks_Orig.push_back(ImageMaskThre);
//	////【2023.04.25】计算下采样模版时的真实缩放系数
//	//this->ScaleingPyrDownX_Template = 1.0*ImageTemplateDown.cols / ImageTemplate.cols;
//	//this->ScaleingPyrDownY_Template = 1.0*ImageTemplateDown.rows / ImageTemplate.rows;
//	//
//	vector<double> wh = { double(ImageMaskDown.cols),double(ImageMaskDown.rows), 0, 1 ,1 ,
//						  double(ImageMaskThre.cols),double(ImageMaskThre.rows) };
//	Informations.push_back(wh);
//	//支持异步缩放的模板匹配
//	for (double s_r = ScaleRMin_Train; s_r <= ScaleRMax_Train; s_r += ScaleRStep_Train) {
//		for (double s_c = ScaleCMin_Train; s_c <= ScaleCMax_Train; s_c += ScaleCStep_Train) {
//			cv::Mat TemplateScaled, MaskScaled;
//			resize(ImageTemplateDown, TemplateScaled, cv::Size(0, 0), s_c, s_r, cv::INTER_LINEAR);
//			resize(ImageMaskDown, MaskScaled, cv::Size(0, 0), s_c, s_r, cv::INTER_LINEAR);
//			Models.push_back(TemplateScaled);
//			Masks.push_back(MaskScaled);
//			//
//			cv::Mat TemplateScaled_Orig, MaskScaled_Orig;
//			resize(ImageTemplate, TemplateScaled_Orig, cv::Size(0, 0), s_c, s_r, cv::INTER_LINEAR);
//			resize(ImageMask, MaskScaled_Orig, cv::Size(0, 0), s_c, s_r, cv::INTER_LINEAR);
//			Models_Orig.push_back(TemplateScaled_Orig);
//			Masks_Orig.push_back(MaskScaled_Orig);
//			//
//			vector<double> wh = { double(TemplateScaled.cols),double(TemplateScaled.rows),0,s_c ,s_r,
//							double(MaskScaled_Orig.cols),double(MaskScaled_Orig.rows) };
//			Informations.push_back(wh);
//			//
//			for (int i = 0; i <= (int)(AngleExtent_Train / AngleStep_Train); i++)
//			{
//				cv::Mat newTemplate, newMask;
//				newTemplate = ImageRotate(TemplateScaled, AngleStart_Train + AngleStep_Train * i);
//				Models.push_back(newTemplate);
//				newMask = ImageRotate(MaskScaled, AngleStart_Train + AngleStep_Train * i);
//				Masks.push_back(newMask);
//				//
//				cv::Mat newTemplate_Orig, newMask_Orig;
//				newTemplate_Orig = ImageRotate(TemplateScaled_Orig, AngleStart_Train + AngleStep_Train * i);
//				Models_Orig.push_back(newTemplate_Orig);
//				newMask_Orig = ImageRotate(MaskScaled_Orig, AngleStart_Train + AngleStep_Train * i);
//				Masks_Orig.push_back(newMask_Orig);
//				//
//				vector<double> wh = { double(TemplateScaled.cols),double(TemplateScaled.rows),AngleStart_Train + AngleStep_Train * i,s_c ,s_r,
//								   double(MaskScaled_Orig.cols),double(MaskScaled_Orig.rows) };
//				Informations.push_back(wh);
//			}
//		}
//	}
//	//
//	Models.push_back(ImageTemplate);
//	Masks.push_back(ImageMaskThre);
//	//
//	this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	//
//}



//【1】创建模板（同步缩放）
void SearchMax::CreateNccModel() {
	if (this->isrunning == 1) {
		return;
	}
	//防冲突标志位
	this->istraining = 1;




	double start = static_cast<double>(cv::getTickCount());


	if (ImageTemplate.data == nullptr) {

		this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		this->istraining = 0;
		return;
	}

	if (ImageMask.size() != ImageTemplate.size() || ImageMask.channels() != ImageTemplate.channels()) {
		ImageMask = cv::Mat(ImageTemplate.size(), ImageTemplate.type(), 255);

	}
	//判断是否需要自动计算各个参数
	if (this->NumLevels_Train == auto_AscII) {
		CountNumLevelsAuto();
	}
	if (this->AngleStep_Train == auto_AscII) {
		CountAngelStepAuto();
	}
	if (this->ScaleRStep_Train == auto_AscII || this->ScaleCStep_Train == auto_AscII) {
		CountScaleStepAuto();
	}
	//
	this->Models.clear();
	this->Masks.clear();
	this->Models_Orig.clear();
	this->Masks_Orig.clear();
	this->Informations.clear();
	cv::Mat ImageMaskThre;
	if (this->ImageMask.data != nullptr && ImageMask.size() == ImageTemplate.size()) {
		threshold(ImageMask, ImageMaskThre, 1, 1, cv::THRESH_BINARY);
	}
	else {
		this->ImageMask = cv::Mat(ImageTemplate.size(), ImageTemplate.type(), 255);
		threshold(ImageMask, ImageMaskThre, 1, 1, cv::THRESH_BINARY);
	}
	//
	cv::Mat ImageTemplateDown;
	PyrDown(ImageTemplate, ImageTemplateDown, NumLevels_Train);
	Models.push_back(ImageTemplateDown);
	Models_Orig.push_back(ImageTemplate);
	//
	cv::Mat ImageMaskDown;
	PyrDown(ImageMaskThre, ImageMaskDown, NumLevels_Train);
	Masks.push_back(ImageMaskDown);
	Masks_Orig.push_back(ImageMaskThre);
	////【2023.04.25】计算下采样模版时的真实缩放系数
	//this->ScaleingPyrDownX_Template = 1.0*ImageTemplateDown.cols / ImageTemplate.cols;
	//this->ScaleingPyrDownY_Template = 1.0*ImageTemplateDown.rows / ImageTemplate.rows;
	//
	vector<double> wh = { double(ImageMaskDown.cols),double(ImageMaskDown.rows), 0, 1 ,1 ,
						  double(ImageMaskThre.cols),double(ImageMaskThre.rows) };
	Informations.push_back(wh);
	//支持异步缩放的模板匹配
	for (double s_r = ScaleRMin_Train; s_r <= ScaleRMax_Train; s_r += ScaleRStep_Train) {
			cv::Mat TemplateScaled, MaskScaled;
			if (ImageTemplateDown.cols*s_r<2 || ImageTemplateDown.rows*s_r < 2) {
				continue;
			}
			resize(ImageTemplateDown, TemplateScaled, cv::Size(0, 0), s_r, s_r, cv::INTER_LINEAR);
			resize(ImageMaskDown, MaskScaled, cv::Size(0, 0), s_r, s_r, cv::INTER_LINEAR);
			Models.push_back(TemplateScaled);
			Masks.push_back(MaskScaled);
			//
			cv::Mat TemplateScaled_Orig, MaskScaled_Orig;
			resize(ImageTemplate, TemplateScaled_Orig, cv::Size(0, 0), s_r, s_r, cv::INTER_LINEAR);
			resize(ImageMask, MaskScaled_Orig, cv::Size(0, 0), s_r, s_r, cv::INTER_LINEAR);
			Models_Orig.push_back(TemplateScaled_Orig);
			Masks_Orig.push_back(MaskScaled_Orig);
			//
			vector<double> wh = { double(TemplateScaled.cols),double(TemplateScaled.rows),0,s_r ,s_r,
							double(MaskScaled_Orig.cols),double(MaskScaled_Orig.rows) };
			Informations.push_back(wh);
			//
			for (int i = 0; i <= (int)(AngleExtent_Train / AngleStep_Train); i++)
			{
				cv::Mat newTemplate, newMask;
				newTemplate = ImageRotate(TemplateScaled, AngleStart_Train + AngleStep_Train * i);
				Models.push_back(newTemplate);
				newMask = ImageRotate(MaskScaled, AngleStart_Train + AngleStep_Train * i);
				Masks.push_back(newMask);
				//
				cv::Mat newTemplate_Orig, newMask_Orig;
				newTemplate_Orig = ImageRotate(TemplateScaled_Orig, AngleStart_Train + AngleStep_Train * i);
				Models_Orig.push_back(newTemplate_Orig);
				newMask_Orig = ImageRotate(MaskScaled_Orig, AngleStart_Train + AngleStep_Train * i);
				Masks_Orig.push_back(newMask_Orig);
				//
				vector<double> wh = { double(TemplateScaled.cols),double(TemplateScaled.rows),AngleStart_Train + AngleStep_Train * i,s_r ,s_r,
								   double(MaskScaled_Orig.cols),double(MaskScaled_Orig.rows) };
				Informations.push_back(wh);
			}
	}
	//
	Models.push_back(ImageTemplate);
	Masks.push_back(ImageMaskThre);
	//
	this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	this->istraining = 0;
	//
}



//#include <opencv2/opencv.hpp>
//#include <cmath>
//
//void matchTemplateMask_ins(cv::Mat img, cv::Mat templ, cv::Mat mask, cv::Mat& result) {
//	// 输入验证
//	CV_Assert(img.channels() == 1 && templ.channels() == 1);
//	CV_Assert(templ.size() == mask.size());
//
//	// 类型转换
//	img.convertTo(img, CV_32F);    // 转浮点
//	templ.convertTo(templ, CV_32F);
//	mask.convertTo(mask, CV_8U);   // 掩膜必须为CV_8U
//	
//	// 预计算模板统计量
//	cv::Mat templMasked;
//	cv::multiply(templ, mask, templMasked, 1.0, CV_32F); // 确保输出为CV_32F
//	cv::Scalar templMeanScalar = cv::mean(templMasked, mask);
//	double templMean = templMeanScalar[0];
//	cv::Mat templZeroMean = templMasked - templMean;
//	cv::Mat templSq;
//	cv::multiply(templZeroMean, templZeroMean, templSq);
//	double templNorm = std::sqrt(cv::sum(templSq)[0]) + 1e-10; // 避免除零
//
//	// 初始化结果矩阵
//	const int resultRows = img.rows - templ.rows + 1;
//	const int resultCols = img.cols - templ.cols + 1;
//	result.create(resultRows, resultCols, CV_32F);
//
//	// 遍历每个位置
//	for (int y = 0; y < resultRows; ++y) {
//		for (int x = 0; x < resultCols; ++x) {
//			// 提取ROI
//			cv::Mat imgROI = img(cv::Rect(x, y, templ.cols, templ.rows));
//
//			// 计算图像ROI统计量
//			cv::Mat imgMasked;
//			cv::multiply(imgROI, mask, imgMasked, 1.0, CV_32F);
//			cv::Scalar imgMeanScalar = cv::mean(imgMasked, mask);
//			double imgMean = imgMeanScalar[0];
//			cv::Mat imgZeroMean = imgMasked - imgMean;
//
//			// 计算协方差和标准差
//			cv::Mat cov;
//			cv::multiply(templZeroMean, imgZeroMean, cov);
//			double covSum = cv::sum(cov)[0];
//			cv::Mat imgSq;
//			cv::multiply(imgZeroMean, imgZeroMean, imgSq);
//			double imgNorm = std::sqrt(cv::sum(imgSq)[0]) + 1e-10; // 避免除零
//
//			// 计算NCC
//			result.at<float>(y, x) = static_cast<float>(covSum / (templNorm * imgNorm));
//		}
//	}
//}






// 计算积分图和平方积分图
void SearchMax::integral_ins(const cv::Mat& img, cv::Mat& sum, cv::Mat& sqsum) {
	int rows = img.rows;
	int cols = img.cols;

	// 初始化积分图和平方积分图
	sum = cv::Mat::zeros(rows + 1, cols + 1, CV_64F);
	sqsum = cv::Mat::zeros(rows + 1, cols + 1, CV_64F);

	// 计算积分图和平方积分图
	for (int i = 1; i <= rows; ++i) {
		double rowSum = 0.0;
		double rowSqSum = 0.0;
		for (int j = 1; j <= cols; ++j) {
			double pixelValue = img.at<double>(i - 1, j - 1);
			rowSum += pixelValue;
			rowSqSum += pixelValue * pixelValue;

			sum.at<double>(i, j) = sum.at<double>(i - 1, j) + rowSum;
			sqsum.at<double>(i, j) = sqsum.at<double>(i - 1, j) + rowSqSum;
		}
	}
}


// 计算均值和标准差
void SearchMax::meanStdDev_ins(const cv::Mat& img, cv::Scalar& mean, cv::Scalar& stddev) {
	int rows = img.rows;
	int cols = img.cols;
	int totalPixels = rows * cols;

	double sum = 0.0;
	double sqSum = 0.0;

	// 计算像素值的和与平方和
	for (int i = 0; i < rows; ++i) {
		for (int j = 0; j < cols; ++j) {
			double pixelValue = img.at<double>(i, j);
			sum += pixelValue;
			sqSum += pixelValue * pixelValue;
		}
	}

	// 计算均值
	mean[0] = sum / totalPixels;

	// 计算标准差
	double variance = (sqSum / totalPixels) - (mean[0] * mean[0]);
	stddev[0] = std::sqrt(variance);
}



bool SearchMax::matchTemplate_ins(cv::Mat& img, cv::Mat& templ, cv::Mat& result)
{
	double invArea = 1. / ((double)templ.rows * templ.cols);
	//
	cv::Mat sum, sqsum;
	cv::Scalar templMean, templSdv;
	double *q0 = 0, *q1 = 0, *q2 = 0, *q3 = 0;
	double templNorm = 0, templSum2 = 0;
	//
	integral_ins(img, sum, sqsum);
	meanStdDev_ins(templ, templMean, templSdv);
	//
	templNorm = templSdv[0] * templSdv[0] + templSdv[1] * templSdv[1] + templSdv[2] * templSdv[2] + templSdv[3] * templSdv[3];
	//
	if (templNorm < DBL_EPSILON)
	{
		result = cv::Scalar::all(1);
		return false;
	}
	//
	templSum2 = templNorm + templMean[0] * templMean[0] + templMean[1] * templMean[1] + templMean[2] * templMean[2] + templMean[3] * templMean[3];
	//
	templSum2 /= invArea;
	templNorm = std::sqrt(templNorm);
	templNorm /= std::sqrt(invArea); // care of accuracy here
	//
	if (sqsum.data == nullptr) {
		return false; // 或抛出异常
	}
	q0 = (double*)sqsum.data;
	q1 = q0 + templ.cols;
	q2 = (double*)(sqsum.data + templ.rows*sqsum.step);
	q3 = q2 + templ.cols;
	//
	if (sum.data == nullptr) {
		return false; // 或抛出异常
	}
	double* p0 = (double*)sum.data;
	double* p1 = p0 + templ.cols;
	double* p2 = (double*)(sum.data + templ.rows*sum.step);
	double* p3 = p2 + templ.cols;
	//
	int sumstep = sum.data ? (int)(sum.step / sizeof(double)) : 0;
	int sqstep = sqsum.data ? (int)(sqsum.step / sizeof(double)) : 0;
	//
	int i, j, k;
	for (i = 0; i < result.rows; i++)
	{
		float* rrow = result.ptr<float>(i);
		int idx = i * sumstep;
		int idx2 = i * sqstep;
		for (j = 0; j < result.cols; j++, idx += 1, idx2 += 1)
		{
			double num = rrow[j], t;
			double wndMean2 = 0, wndSum2 = 0;
			//
			t = p0[idx] - p1[idx] - p2[idx] + p3[idx];
			wndMean2 += t * t;
			num -= t * templMean[0];
			wndMean2 *= invArea;
			//
			t = q0[idx2] - q1[idx2] - q2[idx2] + q3[idx2];
			wndSum2 += t;
			//
			double diff2 = max(wndSum2 - wndMean2, 0.0);
			if (diff2 <= std::min(0.5, 10 * FLT_EPSILON * wndSum2)) {
				t = 0; // avoid rounding errors
			}
			else {
				t = std::sqrt(diff2)*templNorm;
			}
			//
			if (fabs(num) < t) {
				num /= t;
			}
			else if (fabs(num) < t*1.125) {
				num = num > 0 ? 1 : -1;
			}
			else {
				num = 0;
			}
			//
			rrow[j] = (float)num;
		}
	}
	return true;
}




////【2-1】并行对小图做模板匹配
//void SearchMax::matchTemplate_parallel_Down(cv::Mat& Input, vector<cv::Mat>& matchresult)
//{
//	int num = Informations.size();
//	matchresult.resize(num);
//	//
//	double AngleLow = min(this->AngleStart_Run-this->AngleStep_Train,this->AngleStart_Train);
//	double AngleHigh = max(this->AngleStart_Run+ this->AngleExtent_Run + this->AngleStep_Train, this->AngleStart_Train+this->AngleExtent_Train);
//	double ScaleRLow = min(this->ScaleRMin_Run - this->ScaleRStep_Train, this->ScaleRMin_Train);
//	double ScaleRHigh = max(this->ScaleRMax_Run + this->ScaleRStep_Train, this->ScaleRMax_Train);
//	double ScaleCLow = min(this->ScaleCMin_Run - this->ScaleCStep_Train, this->ScaleCMin_Train);
//	double ScaleCHigh = max(this->ScaleCMax_Run + this->ScaleCStep_Train, this->ScaleCMax_Train);
//	//
//
//
//#pragma omp parallel for
//	for (int r = 0; r < num; r++) //这是需要并行计算的for循环
//	{
//		cv::Mat result;
//		//保证模板图像比待匹配图像小
//		//运行搜索范围之外的角度、缩放的模版直接跳过
//		if (Input.cols <= Models[r].cols ||
//			Input.rows <= Models[r].rows ||
//			Informations[r][2]<= AngleLow || 
//			Informations[r][2]>=AngleHigh ||
//			Informations[r][3]<= ScaleCLow ||
//			Informations[r][3]>=ScaleCHigh ||
//			Informations[r][4]<= ScaleRLow ||
//			Informations[r][4]>=ScaleRHigh) {
//			result = cv::Mat::zeros(cv::Size(0, 0), Input.type());
//			//unique_lock<mutex> lck(t_mutex);
//			matchresult[r]= result;
//			continue;
//		}
//		cv::matchTemplate(Input, Models[r], result, matchMode, Masks[r]);  //cv::matchTemplate
//		
//
//		result.setTo(0, result != result); // 替换 NaN 为 0
//		result.setTo(0, result == INFINITY); // 替换正无穷为 0
//		result.setTo(0, result == -INFINITY); // 替换负无穷为 0
//																		   
//		//unique_lock<mutex> lck(t_mutex);
//		matchresult[r]= result;
//	}
//}
//
#include <omp.h>


//【2-1】并行对小图做模板匹配
void SearchMax::matchTemplate_parallel_Down(cv::Mat& Input, vector<cv::Mat>& matchresult)
{
	int num = Informations.size();
	matchresult.resize(num);
	//
	double AngleLow = this->AngleStart_Run-1e-6;
	double AngleHigh =this->AngleStart_Run + this->AngleExtent_Run + 1e-6;
	double ScaleRLow = this->ScaleRMin_Run - 1e-6;
	double ScaleRHigh = this->ScaleRMax_Run + 1e-6;
	double ScaleCLow =this->ScaleCMin_Run - 1e-6;
	double ScaleCHigh = this->ScaleCMax_Run + this->ScaleCStep_Train + 1e-6;
	//

omp_set_num_threads(4);
#pragma omp parallel for
	for (int r = 0; r < num; r++) //这是需要并行计算的for循环
	{
		cv::Mat result;
		//保证模板图像比待匹配图像小
		//运行搜索范围之外的角度、缩放的模版直接跳过
		if (Input.cols >= Models[r].cols &&
			Input.rows >= Models[r].rows &&
			Informations[r][2] >= AngleLow &&
			Informations[r][2] <= AngleHigh &&
			Informations[r][3] >= ScaleCLow &&
			Informations[r][3] <= ScaleCHigh &&
			Informations[r][4] >= ScaleRLow &&
			Informations[r][4] <= ScaleRHigh) {
			cv::matchTemplate(Input, Models[r], result, matchMode, Masks[r]);  //cv::matchTemplate
			//matchTemplateMask_ins(Input, Models[r], Masks[r], result);
			result.setTo(0, result != result); // 替换 NaN 为 0
			result.setTo(0, result == INFINITY); // 替换正无穷为 0
			result.setTo(0, result == -INFINITY); // 替换负无穷为 0
			//unique_lock<mutex> lck(t_mutex);
			matchresult[r] = result;
		}
		else {
			result = cv::Mat::zeros(cv::Size(0, 0), Input.type());
			//unique_lock<mutex> lck(t_mutex);
			matchresult[r] = result;
			continue;
		}

	}
}






void SearchMax::matchTemplate_withoutparallel_Down(cv::Mat& Input, map<int, cv::Mat>& matchresult)
{
	matchresult.clear();
	//
	int num = Informations.size();
	for (int r = 0; r < num; r++) //这是需要并行计算的for循环
	{
		cv::Mat result;
		//保证模板图像比待匹配图像小
		if (Input.cols <= Models[r].cols || Input.rows <= Models[r].rows) {
			result = cv::Mat::zeros(cv::Size(0, 0), Input.type());
			matchresult.insert(pair<int, cv::Mat>(r, result));
			continue;
		}
		cv::matchTemplate(Input, Models[r], result, matchMode, Masks[r]);  //cv::matchTemplate
		//matchTemplateMask_ins(Input, Models[r], Masks[r], result);
		//
		matchresult.insert(pair<int, cv::Mat>(r, result));
	}
}




//【2-2】并行对大图做模板匹配
void SearchMax::matchTemplate_parallel(cv::Mat& Input, double Angle, double ScaleX, double ScaleY, vector<vector<double>>& matchresult)
{
	int num = Informations.size();
	matchresult.resize(num);
    //
omp_set_num_threads(4);
#pragma omp parallel for
	for (int r = 0; r < num; r++) //这是需要并行计算的for循环
	{
		//【测试代码】跳过scale和angle与下采样匹配结果相差较大的模板
		if ((!(abs(Informations[r][2] - Angle) <= max(min(this->AngleStep_Train*2, DEG2RAD(5)), this->AngleStep_Train)
			|| abs(Informations[r][2] - Angle - PI * 2) <= max(min(this->AngleStep_Train * 2, DEG2RAD(5)), this->AngleStep_Train)
			|| abs(Informations[r][2] - Angle + PI * 2) <= max(min(this->AngleStep_Train * 2, DEG2RAD(5)), this->AngleStep_Train))) ||
			abs(Informations[r][3] - ScaleX) > min(0.1, this->ScaleRStep_Train*2) ||
			abs(Informations[r][4] - ScaleY) > min(0.1, this->ScaleRStep_Train*2)) {
			matchresult[r]={-1, -1, -1};
			continue;
		}
		//【测试代码】保证模板图像比待匹配图像小
		if (Input.cols <= Models_Orig[r].cols || Input.rows <= Models_Orig[r].rows) {
			//result = Mat::zeros(Size(0, 0), Input.type());
			//unique_lock<mutex> lck(t_mutex);
			matchresult[r] = { -1, -1, -1 };
			continue;
		}



		//开始局部匹配
		cv::Mat result;
		cv::matchTemplate(Input, Models_Orig[r], result, matchMode, Masks_Orig[r]);  //cv::matchTemplate
		//matchTemplateMask_ins(Input, Models_Orig[r], Masks_Orig[r], result);

																					 //对mask


		result.setTo(0, result != result); // 替换 NaN 为 0
		result.setTo(0, result == INFINITY); // 替换正无穷为 0
		result.setTo(0, result == -INFINITY); // 替换负无穷为 0

		//
		double maxVal;
		cv::Point  maxLoc;
		cv::minMaxLoc(result, NULL, &maxVal, NULL, &maxLoc);
		//unique_lock<mutex> lck(t_mutex);
		matchresult[r] ={maxVal, (double)maxLoc.x, (double)maxLoc.y};
	}
}




//【2-2】并行对大图做模板匹配
void SearchMax::matchTemplate_withoutparallel(cv::Mat& Input, double Angle, double ScaleX, double ScaleY, map<int, vector<double>>& matchresult)
{
	matchresult.clear();
	//
	int num = Informations.size();
	for (int r = 0; r < num; r++) //这是需要并行计算的for循环
	{
		//【测试代码】跳过scale和angle与下采样匹配结果相差较大的模板
		if ((!(abs(Informations[r][2] - Angle) <= max(this->AngleStep_Train, DEG2RAD(5))
			|| abs(Informations[r][2] - Angle - PI * 2) <= max(this->AngleStep_Train, DEG2RAD(5))
			|| abs(Informations[r][2] - Angle + PI * 2) <= max(this->AngleStep_Train, DEG2RAD(5)))) ||
			abs(Informations[r][3] - ScaleX) > max(0.1, this->AngleStep_Train) ||
			abs(Informations[r][4] - ScaleY) > max(0.1, this->AngleStep_Train)) {
			//result = Mat::zeros(Size(0, 0), Input.type());
			matchresult.insert(pair<int, vector<double>>(r, vector<double>{-1, -1, -1}));
			continue;
		}
		//【测试代码】保证模板图像比待匹配图像小
		if (Input.cols <= Models_Orig[r].cols || Input.rows <= Models_Orig[r].rows) {
			//result = Mat::zeros(Size(0, 0), Input.type());
			matchresult.insert(pair<int, vector<double>>(r, vector<double>{-1, -1, -1}));
			continue;
		}
		//开始局部匹配
		cv::Mat result;
		cv::matchTemplate(Input, Models_Orig[r], result, matchMode, Masks_Orig[r]);  //cv::matchTemplate
		//matchTemplateMask_ins(Input, Models_Orig[r], Masks_Orig[r], result);

		//
		double maxVal;
		cv::Point  maxLoc;
		cv::minMaxLoc(result, NULL, &maxVal, NULL, &maxLoc);
		matchresult.insert(pair<int, vector<double>>(r, vector<double>{maxVal, (double)maxLoc.x, (double)maxLoc.y}));
	}

}








void SearchMax::FindNccModel() {

	if (this->istraining == 1) {
		return ;
	}
	//防冲突标志位
	this->isrunning = 1;


	double start = static_cast<double>(cv::getTickCount());


	if (ImageInput.data == nullptr) {
		this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		this->isrunning = 0;
		return;
	}
	if (ImageMaskRun.size() != ImageInput.size() || ImageMaskRun.channels() != ImageInput.channels()) {
		ImageMaskRun = cv::Mat(ImageInput.size(), ImageInput.type(), 1);

	}
	if (this->flagMask) {
		ImageInput = ImageInput(this->maskrect.Trans()).clone();
		ImageMaskRun = ImageMaskRun(this->maskrect.Trans()).clone();
	}


	if (ImageInput.data == nullptr) {
		this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		this->isrunning = 0;
		return;
	}


	//【1】  
	ResultsOut.clear();
	cv::Mat ImageInputDown;
	PyrDown(ImageInput, ImageInputDown, NumLevels_Train);
	//
	cv::Mat ImageMaskRunDown;
	PyrDown(ImageMaskRun, ImageMaskRunDown, NumLevels_Train);

	//【2】在下采样图像上做模板匹配
	vector<MatchResult> ResultPry;   //ResultPry
	if (Masks.size() < Models.size() || Masks.size() == 0) {
		//ResultPry = FindNccModelsDown_1(ImageInputDown);
		this->isrunning = 0;
		return;
	}
	else {
		ResultPry = FindNccModelsDown_mask_1(ImageInputDown,ImageMaskRunDown);
	}



	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	//【3】在原始图像上根据下采样图像的匹配结果做微调
	//循环各个匹配结果附近
	int SearchRange_x = max(20,(int)pow(2,this->NumLevels_Train));
	int SearchRange_y = max(20, (int)pow(2, this->NumLevels_Train));

	//20230601
	cv::Rect rectmask = boundingRect(this->ImageMaskRun);

	for (int i = 0; i < ResultPry.size(); i++) {
		//【3-1】截取输入图像在匹配位置附近的图像
		cv::Rect rect = cv::Rect(max(int(ResultPry[i].Center.x - ImageTemplate.cols * 0.5 - SearchRange_x), 0),
			max(int(ResultPry[i].Center.y - ImageTemplate.rows * 0.5 - SearchRange_y), 0),
			min(int(ImageTemplate.cols + SearchRange_x * 2), ImageInput.cols - 1 - max(int(ResultPry[i].Center.x - ImageTemplate.cols * 0.5 - SearchRange_x), 0)),
			min(int(ImageTemplate.rows + SearchRange_y * 2), ImageInput.rows - 1 - max(int(ResultPry[i].Center.y - ImageTemplate.rows * 0.5 - SearchRange_y), 0)));
		//结合二次匹配划定的检测区和用户设置的ROI区获取最终的检测区
		int rectx1 = rect.x + rect.width;
		int recty1 = rect.y + rect.height;
		rect.x = max(rect.x, rectmask.x);
		rect.y = max(rect.y, rectmask.y);
		rect.width = min(rectmask.x+rectmask.width,rectx1)-rect.x;
		rect.height = min(rectmask.y + rectmask.height, recty1) - rect.y;
		//
		if (rect.width<1 || rect.height<1) {
			continue;
		}
		//
		cv::Mat Input = ImageInput(rect);    //.clone()
		//【3-2】在搜索范围内执行匹配
		vector<vector<double>> matchresult;
		matchTemplate_parallel(Input,ResultPry[i].Angle, ResultPry[i].ScaleX, ResultPry[i].ScaleY, matchresult);
		//
		MatchResult m_result;
		double scoremax = -1;
		int indexmax = -1;
		for (int j = 0; j < matchresult.size(); j++) {
			if (matchresult[j][0]> scoremax && matchresult[j][0] > MinScore_Run) {
				scoremax = matchresult[j][0];
				indexmax = j;
			}
		}
		//
		if (scoremax > MinScore_Run) {
			m_result = MatchResult(cv::Point2f(matchresult[indexmax][1] + Informations[indexmax][5] / 2 + rect.x,
				matchresult[indexmax][2] + Informations[indexmax][6] / 2 + rect.y),
				(Informations[indexmax][2]), matchresult[indexmax][0],
				Informations[indexmax][3], Informations[indexmax][4]);
			ResultsOut.push_back(m_result);
		}
	}

	if (this->flagMask) {
		for (int i = 0; i < ResultsOut.size(); i++) {
			ResultsOut[i].Center.x += this->offsetMaskCut_x;
			ResultsOut[i].Center.y += this->offsetMaskCut_y;
		}
	}


	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	this->isrunning = 0;
	return;
}


//vector<MatchResult> SearchMax::FindNccModelsDown_mask_1(Mat& ImageInput) {
//	//
//	vector<Mat> MatchLocateImg;
//	//【1】
//	TemplateMatchModes matchMode = TM_CCOEFF_NORMED;  //    TM_CCOEFF_NORMED  TM_CCORR_NORMED
//
//	//【2】
//	for (int i = 0; i < Models.size() - 1; i++) {
//		//
//		Mat result;
//		//保证模板图像比待匹配图像小
//		if (ImageInput.cols <= Models[i].cols || ImageInput.rows <= Models[i].rows) {
//			result = Mat::zeros(Size(0, 0), ImageInput.type());
//			MatchLocateImg.push_back(result);
//			continue;
//		}
//		cv::matchTemplate(ImageInput, Models[i], result, matchMode, Masks[i]);  //cv::matchTemplate
//		MatchLocateImg.push_back(result);
//	}
//
//
//	//【3】各个角度及缩放比例的匹配结果汇总
//	vector<MatchResult> MatchResults;
//	//
//	Mat resultScores = Mat::zeros(ImageInput.size(), CV_32FC1);
//	Mat result_index = Mat::zeros(ImageInput.size(), CV_32FC1);
//	//分值越大匹配的越好
//	double scoremax, indexmax;
//	for (int r = 0; r < ImageInput.rows; r++) {
//		for (int c = 0; c < ImageInput.cols; c++) {
//			//【判断分值，并找出分值最高的那个点所在的角度】
//			scoremax = 0.001;
//			indexmax = 0;
//			for (int i = 0; i < MatchLocateImg.size(); i++) {
//				if (MatchLocateImg[i].cols == 0 || MatchLocateImg[i].rows == 0) {
//					continue;
//				}
//				if (c > Informations[i][0] / 2 + 1 &&
//					r > Informations[i][1] / 2 + 1 &&
//					c < ImageInput.cols - Informations[i][0] / 2 - 1 &&
//					r < ImageInput.rows - Informations[i][1] / 2 - 1)
//				{
//					cv::Point p(c - (int(Informations[i][0]) / 2), r - (int(Informations[i][1]) / 2));
//					if (p.x > 0 && p.x < MatchLocateImg[i].cols &&p.y>0 && p.y<MatchLocateImg[i].rows && MatchLocateImg[i].at<float>(p) > scoremax && MatchLocateImg[i].at<float>(p) <= 1) {
//						scoremax = MatchLocateImg[i].at<float>(p);
//						indexmax = i;
//					}
//				}
//			}
//			if (scoremax > MinScore) {
//				resultScores.at<float>(r, c) = scoremax;
//				result_index.at<float>(r, c) = indexmax;
//			}
//		}
//	}
//
//
//	//【4】筛选匹配结果
//	double minVal, maxVal;
//	Point minLoc, maxLoc;
//	cv::minMaxLoc(resultScores, &minVal, &maxVal, &minLoc, &maxLoc);
//	int index = result_index.at<float>(maxLoc);
//	if (maxVal > MinScore) {
//		MatchResult m_result(cv::Point2f(maxLoc.x * pow(2, NumLevels),
//			maxLoc.y * pow(2, NumLevels)), (Informations[index][2]), maxVal,
//			Informations[index][3], Informations[index][4]);
//		MatchResults.push_back(m_result);
//	}
//	//
//	for (int i = 1; i < NumMatches; i++) {
//		maxLoc = getNextMaxLoc(resultScores, maxLoc, 0, Models[0].cols, Models[0].rows, MaxOverlap);
//		maxVal = resultScores.at<float>(maxLoc);
//		index = result_index.at<float>(maxLoc);
//		if (maxVal > MinScore) {
//			MatchResult m_result(cv::Point2f(maxLoc.x * pow(2, NumLevels),
//				maxLoc.y * pow(2, NumLevels)), (Informations[index][2]), maxVal,
//				Informations[index][3], Informations[index][4]);   // - 1
//			MatchResults.push_back(m_result);
//		}
//		else {
//			break;
//		}
//	}
//	//
//	return MatchResults;
//}




vector<MatchResult> SearchMax::FindNccModelsDown_mask_1(cv::Mat& ImageInput, cv::Mat& ImageMask) {
	//【1】
	vector<MatchResult> MatchResults;
	//截取mask矩形框内的图像
	cv::Rect RectMask = boundingRect(ImageMask);
	cv::Mat ImageInputCutMask = ImageInput(RectMask);
	int offset_x = RectMask.x;
	int offset_y = RectMask.y;


	//【2】执行多次模板匹配
	vector<cv::Mat> matchresult;
	matchTemplate_parallel_Down(ImageInputCutMask, matchresult);
	vector<cv::Mat> MatchLocateImg;
	for (int i = 0; i < matchresult.size(); i++) {
		if (matchresult[i].rows!=0 && matchresult[i].cols != 0) {
			MatchLocateImg.push_back(matchresult[i]);
		}
		else {
			cv::Mat result = cv::Mat::zeros(cv::Size(0, 0), ImageInput.type());
			MatchLocateImg.push_back(result);
		}
	}


	//【3】各个角度及缩放比例的匹配结果汇总
	cv::Mat resultScores = cv::Mat::zeros(ImageInputCutMask.size(), CV_32FC1);
	cv::Mat result_index = cv::Mat::zeros(ImageInputCutMask.size(), CV_32FC1);
	float MinScore_RunDown = MinScore_Run * pow(0.95, this->NumLevels_Train);
	//分值越大匹配的越好
	double scoremax, indexmax;
	//
	int ImageInputCutMaskheight = ImageInputCutMask.rows;
	int ImageInputCutMaskwidth = ImageInputCutMask.cols;
	int MatchLocateImgsize = MatchLocateImg.size();
	//
	for (int r = 0; r < ImageInputCutMaskheight; r++) {
		for (int c = 0; c < ImageInputCutMaskwidth; c++) {
			//【判断分值，并找出分值最高的那个点所在的角度】
			scoremax = 0.001;
			indexmax = 0;
			for (int i = 0; i < MatchLocateImgsize; i++) {
				if (MatchLocateImg[i].cols == 0 || MatchLocateImg[i].rows == 0) {
					continue;
				}
				//if (c > Informations[i][0] / 2 + 1 &&
				//	r > Informations[i][1] / 2 + 1 &&
				//	c < ImageInput.cols - Informations[i][0] / 2 - 1 &&
				//	r < ImageInput.rows - Informations[i][1] / 2 - 1)
				{
					cv::Point p(c - (int(Informations[i][0]) / 2), r - (int(Informations[i][1]) / 2));
					if (p.x > 0 &&
						p.x < MatchLocateImg[i].cols &&
						p.y>0 &&
						p.y<MatchLocateImg[i].rows &&
						MatchLocateImg[i].at<float>(p) > scoremax) {  //&& MatchLocateImg[i].at<float>(p) <= 1
						scoremax = MatchLocateImg[i].at<float>(p);
						indexmax = i;
					}
				}
			}
			if (scoremax > MinScore_RunDown) {
				resultScores.at<float>(r, c) = scoremax;
				result_index.at<float>(r, c) = indexmax;
			}
		}
	}


	//【4】筛选匹配结果
	double minVal, maxVal;
	cv::Point minLoc, maxLoc;
	cv::minMaxLoc(resultScores, &minVal, &maxVal, &minLoc, &maxLoc);
	int index = result_index.at<float>(maxLoc);
	if (maxVal > MinScore_RunDown) {
		MatchResult m_result(cv::Point2f((maxLoc.x+ offset_x) * pow(2, NumLevels_Train),
			(maxLoc.y+offset_y) * pow(2, NumLevels_Train)), (Informations[index][2]), maxVal,
			Informations[index][3], Informations[index][4]);
		MatchResults.push_back(m_result);
	}
	//
	for (int i = 1; i < NumMatches_Run; i++) {
		maxLoc = getNextMaxLoc(resultScores, maxLoc, 0, Models[0].cols, Models[0].rows, MaxOverlap_Run);
		maxVal = resultScores.at<float>(maxLoc);
		index = result_index.at<float>(maxLoc);
		if (maxVal > MinScore_RunDown) {
			MatchResult m_result(cv::Point2f((maxLoc.x + offset_x)* pow(2, NumLevels_Train),
				(maxLoc.y + offset_y)  * pow(2, NumLevels_Train)), (Informations[index][2]), maxVal,
				Informations[index][3], Informations[index][4]);   // - 1
			MatchResults.push_back(m_result);
		}
		else {
			break;
		}
	}
	//
	return MatchResults;
}







//【3】参数计算及设置
//自动计算金字塔层数和对应的Score
//参考条件1：短边像素小于8
//参考条件2：图像相似性和结构信息
bool SearchMax::CountNumLevelsAuto() {
	if (ImageTemplate.data == nullptr) {
		return false;
	}
	if (min(ImageTemplate.cols, ImageTemplate.rows) <= 8) {
		this->NumLevels_Train = 0;
		return false;
	}
	//【1】计算短边像素大于8的金字塔
	vector<cv::Mat> TemplateNumLevels;
	int LineShort = min(ImageTemplate.cols, ImageTemplate.rows);
	int NumLevels_now = 1;
	while (LineShort > 16) {
		cv::Mat ImageTemplateDown;
		this->PyrDown(ImageTemplate, ImageTemplateDown, NumLevels_now);
		LineShort = min(ImageTemplateDown.cols, ImageTemplateDown.rows);
		if (LineShort > 16) {
			TemplateNumLevels.push_back(ImageTemplateDown);
		}
		NumLevels_now++;
	}
	//【2】逐层判断信息量是不是足够
	//[1]
	double minVal, maxVal;
	cv::Point minLoc, maxLoc;
	cv::minMaxLoc(ImageTemplate, &minVal, &maxVal, &minLoc, &maxLoc);
	double GrayvalSub = maxVal - minVal;
	//[2]
	bool flag = 0;
	for (int i = TemplateNumLevels.size() - 1; i >= 0; i--) {
		//判断最高灰度和最低灰度的差值
		cv::minMaxLoc(TemplateNumLevels[i], &minVal, &maxVal, &minLoc, &maxLoc);
		if (maxVal - minVal < GrayvalSub*0.5) {
			continue;
		}
		else {
			this->NumLevels_Train = i + 1;
			flag = 1;
			break;
		}
	}
	if (flag == 0) {
		NumLevels_Train = TemplateNumLevels.size() + 1;
		return false;
	}
	if (this->NumLevels_Train<0 || this->NumLevels_Train>100) {
		this->NumLevels_Train = 4;
	}
	return true;
}


//自动计算旋转角度步长
//参考条件：两相邻模板的长与宽最小差异不少于一个像素
bool SearchMax::CountAngelStepAuto() {
	if (ImageTemplate.data == nullptr) {
		return false;
	}
	if (this->NumLevels_Train < 1) {
		return false;
	}
	//下采样
	cv::Mat ImageMask = cv::Mat(ImageTemplate.size(), ImageTemplate.type(), 255);
	this->PyrDown(ImageMask, ImageMask, this->NumLevels_Train);
	//
	//以1度为基准，算跨几个1度时长宽差异大于1度
	double PixelChange = 0;
	double angel = 0;
	while (angel < this->AngleExtent_Train) {
		cv::Mat ImageRotated = ImageRotate(ImageMask, angel);
		threshold(ImageRotated, ImageRotated, 128, 255, cv::THRESH_BINARY);
		//
		PixelChange = 0;
		for (int r = 0; r < ImageMask.rows; r++) {
			for (int c = 0; c < ImageMask.cols; c++) {
				if (ImageRotated.at<uchar>(r, c) < 1) {
					PixelChange+=1;
				}
			}
		}
		//
		if (PixelChange > 1) {
			this->AngleStep_Train = angel;
			return true;
		}
		angel += DEG2RAD(0.1);
	}
	//
	this->AngleStep_Train = DEG2RAD(1);
	return true;
}



bool SearchMax::CountScaleStepAuto() {
	if (ImageTemplate.data == nullptr) {
		return false;
	}
	if (this->NumLevels_Train < 1) {
		return false;
	}
	//下采样
	cv::Mat ImageTemplateDown;
	this->PyrDown(ImageTemplate, ImageTemplateDown, this->NumLevels_Train);
	//
	this->ScaleCStep_Train = double(1) / ImageTemplateDown.cols;
	this->ScaleRStep_Train = double(1) / ImageTemplateDown.rows;
	//
	return true;
}



//参数设置
bool SearchMax::SetParameter_Train(ParamNamesSearchMax_Train ParamName,float& AngleStep_Train_,float&ScaleStep_Train_,int& NumLevels_Train_) {
	this->NumLevels_Train = ParamName.NumLevels_Train;
	//this->AngleStart_Train = ParamName.AngleStart_Train;
	//this->AngleExtent_Train = ParamName.AngleExtent_Train;
	this->AngleStart_Train = -(ParamName.AngleStart_Train + ParamName.AngleExtent_Train);
	this->AngleExtent_Train = ParamName.AngleExtent_Train;
	//
	this->AngleStep_Train = ParamName.AngleStep_Train;
	//
	this->ScaleRMin_Train = max(ParamName.ScaleRMin_Train,0.01);
	this->ScaleRMax_Train = max(ParamName.ScaleRMax_Train, this->ScaleRMin_Train);
	this->ScaleRStep_Train = ParamName.ScaleRStep_Train;
	this->ScaleCMin_Train = this->ScaleRMin_Train;
	this->ScaleCMax_Train = this->ScaleRMax_Train;
	this->ScaleCStep_Train = ParamName.ScaleCStep_Train;
	//
	if (ParamName.IfAutoNumLevels_Train != 0) {
		if (ImageTemplate.data == nullptr) {
			NumLevels_Train = auto_AscII;
		}
		else {
			this->CountNumLevelsAuto();
		}
	}
	//
	if (ParamName.IfAutoAngleStep_Train != 0) {
		if (ImageTemplate.data == nullptr) {
			AngleStep_Train = auto_AscII;
		}
		else {
			this->CountAngelStepAuto();
		}
	}
	if (ParamName.IfAutoScaleStep_Train != 0) {
		if (ImageTemplate.data == nullptr) {
			ScaleRStep_Train = auto_AscII;
			ScaleCStep_Train = auto_AscII;
		}
		else {
			this->CountScaleStepAuto();
		}
	}
	//
	//this->AngleStep_Train = DEG2RAD(1);
	//
	AngleStep_Train_ = this->AngleStep_Train;
	ScaleStep_Train_ = this->ScaleRStep_Train;
	NumLevels_Train_ = this->NumLevels_Train;

	//
	//this->NumLevels_Train = 3;
	return true;
}



bool SearchMax::SetParameter_Run(ParamNamesSearchMax_Run ParamName) {
	this->MinScore_Run = ParamName.MinScore_Run;
	this->NumMatches_Run = ParamName.NumMatches_Run;
	this->MaxOverlap_Run = ParamName.MaxOverlap_Run;
	//
	//this->AngleStart_Run = ParamName.AngleStart_Run;
	//this->AngleExtent_Run = ParamName.AngleExtent_Run;
	//
	this->AngleStart_Run = -(ParamName.AngleStart_Run + ParamName.AngleExtent_Run);
	this->AngleExtent_Run = ParamName.AngleExtent_Run;
	//
	this->ScaleRMin_Run = ParamName.ScaleRMin_Run;
	this->ScaleRMax_Run = ParamName.ScaleRMax_Run;
	this->ScaleCMin_Run = ParamName.ScaleCMin_Run;
	this->ScaleCMax_Run = ParamName.ScaleCMax_Run;
	return true;
}




//【4】模板读写
bool SearchMax::WriteModel(string path) {
	if (Models.size() == 0 || Masks.size() == 0 || Informations.size() == 0) {
		return false;
	}
	cv::FileStorage fs(path, cv::FileStorage::WRITE);
	fs << "model_size" << int(Models.size());

	for (int i = 0; i < Models.size(); i++) {
		fs << "model_id" + to_string(i) << i;
		//写入模板图（width、height、灰度）
		fs << "model" + to_string(i) << i;
		fs << "model_width" + to_string(i) << Models[i].cols;
		fs << "model_height" + to_string(i) << Models[i].rows;
		fs << "model_mat" + to_string(i) << Models[i];

		//写入掩膜图（width、height、灰度）
		fs << "mask" + to_string(i) << i;
		fs << "mask_width" + to_string(i) << Masks[i].cols;
		fs << "mask_height" + to_string(i) << Masks[i].rows;
		fs << "mask_mat" + to_string(i) << Masks[i];
		//写入Informations
		fs << "Informations" + to_string(i) << i;
		fs << "Informations_size" + to_string(i) << int(Informations[i].size());
		fs << "informations" + to_string(i) << Informations[i];
	}

	return true;
}



bool SearchMax::ReadModel(string path) {
	cv::FileStorage fs(path, cv::FileStorage::READ);
	Models.clear();
	Masks.clear();
	Informations.clear();
	//
	int Modelsize = 0;
	fs["model_size"] >> Modelsize;
	//
	for (int i = 0; i < Modelsize; i++) {
		cv::Mat Model_Mat;
		fs["model_mat" + to_string(i)] >> Model_Mat;

		//写入掩膜图（width、height、灰度）
		cv::Mat Mask_Mat;
		fs["mask_mat" + to_string(i)] >> Mask_Mat;

		//写入Informations
		vector<double> information;
		fs["informations" + to_string(i)] >> information;

		//
		Models.push_back(Model_Mat);
		Masks.push_back(Mask_Mat);
		Informations.push_back(information);

	}
	fs.release();
	return true;
}






//【5】辅助函数
SearchMax::SearchMax() {
	//[创建模板]
	NumLevels_Train = auto_AscII;
	AngleStart_Train = -0.1;
	AngleExtent_Train = 0.2;    //旋转角度范围
	AngleStep_Train = 0.1;


	//[查找模板]
	MinScore_Run = 0.7;
	NumMatches_Run = 1;
	MaxOverlap_Run = 0.7;
	//MatchMode = 5;

	//运行状态
	ProcessingTime = 0;


	//【测试代码：支持异步缩放新增】
	ScaleRMin_Train = 0.9;
	ScaleRMax_Train = 1.1;
	ScaleRStep_Train = auto_AscII;
	ScaleCMin_Train = 0.9;
	ScaleCMax_Train = 1.1;
	ScaleCStep_Train = auto_AscII;

	ScaleRMin_Run = 0.9;
	ScaleRMax_Run = 1.1;
	ScaleCMin_Run = 0.9;
	ScaleCMax_Run = 1.1;
	AngleStart_Run = -0.1;
	AngleExtent_Run = 0.2;    //旋转角度范围
	//
	this->isrunning = 0;
	this->istraining = 0;
}



cv::Mat SearchMax::Crop_Mask_Mat(cv::Mat &ImageInput, cv::Mat& ImageMask) {
	if (ImageInput.cols != ImageMask.cols ||
		ImageInput.rows != ImageMask.rows ||
		ImageMask.channels() != 1) {
		return ImageInput.clone();
	}
	//
	cv::Mat ImageOut = cv::Mat::zeros(ImageInput.size(), ImageInput.type());
	if (ImageInput.channels() == 1) {
		for (int r = 0; r < ImageInput.rows; r++) {
			for (int c = 0; c < ImageInput.cols; c++) {
				if (ImageMask.at<uchar>(cv::Point(c, r)) != 0) {
					ImageOut.at<uchar>(cv::Point(c, r)) = ImageInput.at<uchar>(cv::Point(c, r));
				}
			}
		}
	}
	else if (ImageInput.channels() == 3) {
		for (int r = 0; r < ImageInput.rows; r++) {
			for (int c = 0; c < ImageInput.cols; c++) {
				if (ImageMask.at<uchar>(cv::Point(c, r)) != 0) {
					ImageOut.at<cv::Vec3b>(cv::Point(c, r))[0] = ImageInput.at<cv::Vec3b>(cv::Point(c, r))[0];
					ImageOut.at<cv::Vec3b>(cv::Point(c, r))[1] = ImageInput.at<cv::Vec3b>(cv::Point(c, r))[1];
					ImageOut.at<cv::Vec3b>(cv::Point(c, r))[2] = ImageInput.at<cv::Vec3b>(cv::Point(c, r))[2];
				}
			}
		}
	}
	else {
		return ImageInput.clone();
	}
	return ImageOut;
}



//旋转图像
cv::Mat SearchMax::ImageRotate(cv::Mat image, double angle)
{
	cv::Mat newImg;
	cv::Point2f pt = cv::Point2f((float)image.cols / 2, (float)image.rows / 2);
	cv::Mat M = cv::getRotationMatrix2D(pt, RAD2DEG(angle), 1.0);
	cv::warpAffine(image, newImg, M, image.size());
	return newImg;
}



//对模板图像和待检测图像分别进行图像金字塔下采样
void SearchMax::PyrDown(cv::Mat ImageInput, cv::Mat& ImageDown, int NumLevels) {
	if (ImageInput.cols < 3 || ImageInput.rows < 3) {
		return;
	}
	if (NumLevels < 1) {
		ImageDown = ImageInput.clone();
		return;
	}
	//【1】实现方式1：金字塔逐层下采样
	//for (int i = 0; i < NumLevels; i++)
	//{
	//	if (min(ImageInput.rows,ImageInput.cols)<2) {
	//		return;
	//	}
	//	pyrDown(ImageInput, ImageDown, Size(ImageInput.cols / 2, ImageInput.rows / 2));
	//	ImageInput = ImageDown.clone();
	//}
	//【2】实现方式2：直接resize
	resize(ImageInput, ImageDown, cv::Size(ImageInput.cols / pow(2, NumLevels), ImageInput.rows / pow(2, NumLevels)));

	return;
}



cv::Point SearchMax::getNextMaxLoc(cv::Mat& result, cv::Point maxLoc, int minValue, int templatW, int templatH, double MaxOverlap)
{
	// 先将第一个最小值点附近两倍模板宽度和高度的都设置为最大值防止产生干扰
	int startX = maxLoc.x - templatW * MaxOverlap;
	int startY = maxLoc.y - templatH * MaxOverlap;
	int endX = maxLoc.x + templatW * MaxOverlap;
	int endY = maxLoc.y + templatH * MaxOverlap;
	if (startX < 0 || startY < 0)
	{
		startX = 0;
		startY = 0;
	}
	if (endX > result.cols - 1 || endY > result.rows - 1)
	{
		endX = result.cols - 1;
		endY = result.rows - 1;
	}
	int y, x;
	for (y = startY; y < endY; y++)
	{
		float* dataresult = result.ptr<float>(y);
		for (x = startX; x < endX; x++)
		{
			dataresult[x] = minValue;
		}
	}
	// 然后得到下一个最小值并且返回
	double new_minValue, new_maxValue;
	cv::Point new_minLoc, new_maxLoc;
	cv::minMaxLoc(result, &new_minValue, &new_maxValue, &new_minLoc, &new_maxLoc);
	return new_maxLoc;
}




//获取旋转后矩形对应的端点坐标
vector<cv::Point2f> SearchMax::GetRotatePoints(cv::Mat ImageInput, cv::Rect inRect, double angle)
{
	cv::Rect rect = inRect;
	vector<cv::Point2f>pts;
	cv::Point2f center = cv::Point2f(ImageInput.cols / 2, ImageInput.rows / 2);
	cv::Mat M = getRotationMatrix2D(center, RAD2DEG(angle), 1.0);
	//cout << M << endl;
	cv::Mat ptMat = cv::Mat::ones(3, 4, CV_32FC1);
	ptMat.at<float>(0, 0) = 0;
	ptMat.at<float>(0, 1) = (float)rect.width - 1;
	ptMat.at<float>(0, 2) = (float)rect.width - 1;
	ptMat.at<float>(0, 3) = 0;
	ptMat.at<float>(1, 0) = 0;
	ptMat.at<float>(1, 1) = 0;
	ptMat.at<float>(1, 2) = (float)rect.height - 1;
	ptMat.at<float>(1, 3) = (float)rect.height - 1;

	M.convertTo(M, CV_32F);

	cv::Mat result = M * ptMat;
	//cout << result << endl;
	pts.push_back(cv::Point(result.at<float>(0, 0), result.at<float>(1, 0)));
	pts.push_back(cv::Point(result.at<float>(0, 1), result.at<float>(1, 1)));
	pts.push_back(cv::Point(result.at<float>(0, 2), result.at<float>(1, 2)));
	pts.push_back(cv::Point(result.at<float>(0, 3), result.at<float>(1, 3)));
	return pts;
}



void SearchMax::ClearNccModel() {
}



double SearchMax::getProcessingTime() {
	return this->ProcessingTime;
}





//绘制ImageMask和ImageMaskRun
//【1】【训练用】生成ImageMask（生成一张大图）
//[1-1]圆、椭圆
void  SearchMax::CreateMask_Train( double x, double y, double radiusL, double radiusS, double angle, int flag) {
	if (this->ImageTemplate.data == nullptr || this->ImageTemplate.rows <1 || this->ImageTemplate.cols < 1) {
		return;
	}
	if (flag>0) {
		this->ImageMask = cv::Mat::zeros(this->ImageTemplate.rows, this->ImageTemplate.cols, CV_8UC1);
		ellipse(this->ImageMask, cv::RotatedRect(cv::Point2d(x, y), cv::Size2d(radiusL * 2, radiusS * 2), RAD2DEG(angle)), 255, cv::FILLED);
	}
	else {
		this->ImageMask = cv::Mat(this->ImageTemplate.rows, this->ImageTemplate.cols, CV_8UC1,255);
		ellipse(this->ImageMask, cv::RotatedRect(cv::Point2d(x, y), cv::Size2d(radiusL * 2, radiusS * 2), RAD2DEG(angle)), 0, cv::FILLED);
	}

}

//[1-2]polygon、矩形、affinerect
void  SearchMax::CreateMask_Train( vector<cv::Point> polygon, int flag) {
	if (this->ImageTemplate.data == nullptr || this->ImageTemplate.rows < 1 || this->ImageTemplate.cols < 1) {
		return;
	}
	//
	if (polygon.size() == 0) {
		ImageMask = cv::Mat(0, 0, CV_8UC1,255);
		return;
	}


	//【1】矫正为至少三点
	if (polygon.size() == 1) {
		//判断是否在图像范围内
		polygon.push_back(polygon.back());
		polygon.push_back(polygon.back());
	}
	else if (polygon.size() == 2) {
		polygon.push_back(polygon.back());
	}


	//【2】判断是否共线或接近共线
	cv::RotatedRect rect_r = minAreaRect(polygon);
	if (min(rect_r.size.height, rect_r.size.width) < 0.51) {
		//【共线，需要特殊处理】
		if (flag != 0) {
			this->ImageMask = cv::Mat(this->ImageTemplate.rows, this->ImageTemplate.cols, CV_8UC1, cv::Scalar(0));
			fillPoly(this->ImageMask, polygon, 255);
		}
		else {
			this->ImageMask = cv::Mat(this->ImageTemplate.rows, this->ImageTemplate.cols, CV_8UC1, cv::Scalar(255));
			fillPoly(this->ImageMask, polygon, 0);
		}
	}
	else {
		//【不共线，正常处理】
		if (flag > 0) {
			this->ImageMask = cv::Mat::zeros(this->ImageTemplate.rows, this->ImageTemplate.cols, CV_8UC1);
			//【防呆】逐点判断是否越界
			for (int i = 0; i < polygon.size(); i++) {
				if (polygon[i].x < 0) {
					polygon[i].x = 0;
				}
				if (polygon[i].x >= this->ImageMask.cols) {
					polygon[i].x = this->ImageMask.cols - 1;
				}
				if (polygon[i].y < 0) {
					polygon[i].y = 0;
				}
				if (polygon[i].y >= this->ImageMask.rows) {
					polygon[i].y = this->ImageMask.rows - 1;
				}
			}
			//
			fillPoly(this->ImageMask, polygon, 255);
		}
		else {
			this->ImageMask = cv::Mat(this->ImageTemplate.rows, this->ImageTemplate.cols, CV_8UC1, 255);
			//【防呆】逐点判断是否越界
			for (int i = 0; i < polygon.size(); i++) {
				if (polygon[i].x < 0) {
					polygon[i].x = 0;
				}
				if (polygon[i].x >= this->ImageMask.cols) {
					polygon[i].x = this->ImageMask.cols - 1;
				}
				if (polygon[i].y < 0) {
					polygon[i].y = 0;
				}
				if (polygon[i].y >= this->ImageMask.rows) {
					polygon[i].y = this->ImageMask.rows - 1;
				}
			}
			//
			fillPoly(this->ImageMask, polygon, 0);
		}
	}


}



//【2】【匹配用】生成ImageMaskRun（生成一张大图）
//[2-1]圆、椭圆
void  SearchMax::CreateMask_Run(double x, double y, double radiusL, double radiusS, double angle, int flag) {
	if (this->ImageInput.data == nullptr || this->ImageInput.rows < 1 || this->ImageInput.cols < 1) {
		return;
	}
	if (flag > 0) {
		this->ImageMaskRun = cv::Mat::zeros(this->ImageInput.rows, this->ImageInput.cols, CV_8UC1);
		ellipse(this->ImageMaskRun, cv::RotatedRect(cv::Point2d(x, y), cv::Size2d(radiusL * 2, radiusS * 2), RAD2DEG(angle)), 255, cv::FILLED);
	}
	else {
		this->ImageMaskRun = cv::Mat::ones(this->ImageInput.rows, this->ImageInput.cols, CV_8UC1);
		ellipse(this->ImageMaskRun, cv::RotatedRect(cv::Point2d(x, y), cv::Size2d(radiusL * 2, radiusS * 2), RAD2DEG(angle)), 0, cv::FILLED);
	}

}

//[2-2]polygon、矩形、affinerect
void  SearchMax::CreateMask_Run(vector<cv::Point> polygon, int flag) {
	if (this->ImageInput.data == nullptr || this->ImageInput.rows < 1 || this->ImageInput.cols < 1) {
		return;
	}
	//
	if (polygon.size() ==0) {
		ImageMaskRun = cv::Mat(0,0, CV_8UC1,255);
		return;
	}

	//【1】矫正为至少三点
	if (polygon.size() == 1) {
		//判断是否在图像范围内
		polygon.push_back(polygon.back());
		polygon.push_back(polygon.back());
	}
	else if (polygon.size() == 2) {
		polygon.push_back(polygon.back());
	}


	//【2】判断是否共线或接近共线
	cv::RotatedRect rect_r = minAreaRect(polygon);
	if (min(rect_r.size.height, rect_r.size.width) < 0.51) {
		//【共线，需要特殊处理】
		if (flag != 0) {
			this->ImageMask = cv::Mat(this->ImageInput.rows, this->ImageInput.cols, CV_8UC1, cv::Scalar(0));
			fillPoly(this->ImageMask, polygon, 255);
		}
		else {
			this->ImageMask = cv::Mat(this->ImageInput.rows, this->ImageInput.cols, CV_8UC1, cv::Scalar(255));
			fillPoly(this->ImageMask, polygon, 0);
		}
	}
	else {
		//【不共线，正常处理】
		if (flag > 0) {
			this->ImageMaskRun = cv::Mat::zeros(this->ImageInput.rows, this->ImageInput.cols, CV_8UC1);
			//【防呆】逐点判断是否越界
			for (int i = 0; i < polygon.size(); i++) {
				if (polygon[i].x < 0) {
					polygon[i].x = 0;
				}
				if (polygon[i].x >= this->ImageMaskRun.cols) {
					polygon[i].x = this->ImageMaskRun.cols - 1;
				}
				if (polygon[i].y < 0) {
					polygon[i].y = 0;
				}
				if (polygon[i].y >= this->ImageMaskRun.rows) {
					polygon[i].y = this->ImageMaskRun.rows - 1;
				}
			}
			//
			fillPoly(this->ImageMaskRun, polygon, 255);
		}
		else {
			this->ImageMaskRun = cv::Mat(this->ImageInput.rows, this->ImageInput.cols, CV_8UC1, 255);
			//【防呆】逐点判断是否越界
			for (int i = 0; i < polygon.size(); i++) {
				if (polygon[i].x < 0) {
					polygon[i].x = 0;
				}
				if (polygon[i].x >= this->ImageMaskRun.cols) {
					polygon[i].x = this->ImageMaskRun.cols - 1;
				}
				if (polygon[i].y < 0) {
					polygon[i].y = 0;
				}
				if (polygon[i].y >= this->ImageMaskRun.rows) {
					polygon[i].y = this->ImageMaskRun.rows - 1;
				}
			}
			//
			fillPoly(this->ImageMaskRun, polygon, 0);
		}
	}
	
}
