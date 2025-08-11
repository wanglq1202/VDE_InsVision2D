#include"pch.h"
#include"SobelEdgeTool.h"

//【1】
SobelEdgeTool::SobelEdgeTool() {

	IfAVXsurpport = supportsAVX();
	//
	this->m_dAmplitudescaling = 1;
	this->m_iAftertreatmentType = 0;
	this->m_dFullPixelThreshold = 20;
	this->m_dHysteresisThresholdLow = 10;
	this->m_dHysteresisThresholdHigh = 20;
	this->m_dHysteresisEdgeGrayval = 255;
	this->m_dHysteresisNonEdgeGrayval = 0;
	/*ImageMask = cv::Mat::ones(Size(0,0),CV_8UC1);*/
	this->ImageMaskCut = cv::Mat::ones(cv::Size(0, 0), CV_8UC1);
	this->maskrect = cv::Rect(0,0,0,0);
	this->offsetMaskCut_x = 0;
	this->offsetMaskCut_y = 0;
}

SobelEdgeTool::SobelEdgeTool(ParamNamesSobel param) {

	IfAVXsurpport = supportsAVX();
	//
	this->m_dAmplitudescaling = param.Amplitudescaling_Sobel;
	this->m_iAftertreatmentType = param.AftertreatmentType_Sobel;
	this->m_dFullPixelThreshold = param.FullPixelThreshold_Sobel;
	this->m_dHysteresisThresholdLow = param.HysteresisThresholdLow_Sobel;
	this->m_dHysteresisThresholdHigh = param.HysteresisThresholdHigh_Sobel;
	this->m_dHysteresisEdgeGrayval = param.HysteresisEdgeGrayval_Sobel;
	this->m_dHysteresisNonEdgeGrayval = param.HysteresisNonEdgeGrayval_Sobel;
	/*ImageMask = cv::Mat::ones(Size(0,0),CV_8UC1);*/
	this->ImageMaskCut = cv::Mat::ones(cv::Size(0, 0), CV_8UC1);
	this->maskrect = cv::Rect(0, 0, 0, 0);
	this->offsetMaskCut_x = 0;
	this->offsetMaskCut_y = 0;
}

bool SobelEdgeTool::SetParameters(ParamNamesSobel param) {
	this->m_dAmplitudescaling = param.Amplitudescaling_Sobel;
	this->m_iAftertreatmentType = param.AftertreatmentType_Sobel;
	this->m_dFullPixelThreshold = param.FullPixelThreshold_Sobel;
	this->m_dHysteresisThresholdLow = param.HysteresisThresholdLow_Sobel;
	this->m_dHysteresisThresholdHigh = param.HysteresisThresholdHigh_Sobel;
	this->m_dHysteresisEdgeGrayval = param.HysteresisEdgeGrayval_Sobel;
	this->m_dHysteresisNonEdgeGrayval = param.HysteresisNonEdgeGrayval_Sobel;
	return true;
}



//不支持intersection
bool SobelEdgeTool::RunSobel(cv::Mat& EdgeMagnitudeImage, cv::Mat& EdgeAngleImage) {
	if (this->flagMask==0) {
		this->ImageMaskCut = cv::Mat::ones(ImageInput.size(), ImageInput.type());
		this->maskrect = cv::Rect(0,0, ImageInput.cols, ImageInput.rows);
		this->offsetMaskCut_x =0;
		this->offsetMaskCut_y =0;
	}

	//
	Sobelfilter_angle(this->ImageInput, EdgeMagnitudeImage,EdgeAngleImage);

	//【如果不是矩形区域】
	//if (IfMatHaveElement(this->ImageMask_cut, 0)) {
	//	this->intersection(this->ImageResultSobel, this->ImageMask_cut);
	//}


	EdgeMagnitudeImage = EdgeMagnitudeImage * m_dAmplitudescaling;
	return true;
}



//bak：支持intersection

//bool SobelEdgeTool::RunSobel() {
//	if (this->ImageMask_cut.cols==0 || this->ImageMask_cut.rows == 0) {
//		this->ImageMask_cut = cv::Mat::ones(ImageInput.size(), ImageInput.type());
//	}
//
//	double start, time1,time2,time3;
//	start = static_cast<double>(getTickCount());
//
//	Mat ImageMaskDilate;
//	dilate(ImageMask_cut, ImageMaskDilate, element);
//
//
//	time1 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//	//【方式1】直接最小外接矩形内都处理
//	//Sobelfilter(this->ImageInput, ImageMaskDilate, this->ImageResultSobel);
//	//
//
//	//【方式2】
//	//Mat sobel;
//	//Sobelfilter(this->ImageInput, ImageMaskDilate, sobel);
//	////
//	//cv::Rect rect = boundingRect(this->ImageMask);
//	//Mat ImageMaskCut = this->ImageMask(rect).clone();
//	//this->intersection(sobel, ImageMaskCut, this->ImageResultSobel);
//	//this->ImageResultSobel = this->ImageResultSobel * m_dAmplitudescaling;
//
//
//	//【方式3】
//	Sobelfilter(this->ImageInput, ImageMaskDilate, this->ImageResultSobel);
//
//
//	time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//	//【如果不是矩形区域】
//	if (IfMatHaveElement(this->ImageMask_cut, 0)) {
//		this->intersection(this->ImageResultSobel, this->ImageMask_cut);
//	}
//	
//
//	////this->ImageResultSobel = this->ImageResultSobel / 4;
//	this->ImageResultSobel = this->ImageResultSobel * m_dAmplitudescaling;
//	time3= ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	return true;
//}



//全像素峰值
void SobelEdgeTool::ThresholdTraverve_128(const cv::Mat& ImageInput, cv::Mat& ImageThresh,
	int ThreshLow) {

	__m128i threshlow = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个8位无符号整数

	//
	ImageThresh = cv::Mat(ImageInput.size(), ImageInput.type(), 0);
	for (int r = 0; r < ImageInput.rows; r++) {
		const uchar* imageinput_data_r = ImageInput.ptr<uchar>(r);
		uchar* ptr_ImageThresh_r = ImageThresh.ptr<uchar>(r);
		//128,每次处理16个像素
		int c;
		for (c = 0; c < ImageInput.cols - 15; c += 16) {
			//[1]读入数据(Input和Mask)
			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data_r + c));
			//[2]全图阈值分割，前景赋fg，背景赋bg
			//[2-1]
			//是否小于低阈值（小于低阈值为255，大于低阈值为0）
			__m128i result_temp10 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_min_epu8(p1aL_input, threshlow), threshlow), zero_128_8));   //_mm_cmpgt_epi8
			__m128i result_flag = _mm_sub_epi8(fuone_128_8, result_temp10);
			//[2-2]前景设为fore，背景设为back
			__m128i p1aL_result = _mm_blendv_epi8(zero_128_8, fuone_128_8, result_flag);
			//[4]保存结果
			_mm_storeu_si128((__m128i *)(ptr_ImageThresh_r + c), p1aL_result);

		}
		//补齐处理图像剩余几列数据
		for (; c < ImageInput.cols; c += 1)
		{
			if (*(imageinput_data_r + c) >= ThreshLow) {
				*(ptr_ImageThresh_r + c) = 255;
			}
			else {
				*(ptr_ImageThresh_r + c) = 0;
			}
		}
	}
}





bool SobelEdgeTool::RunAfterSobel(const cv::Mat& EdgeMagnitudeImage, cv::Mat& FinalMagnitudeImage) {
	int height = EdgeMagnitudeImage.rows;
	int width = EdgeMagnitudeImage.cols;


	if (m_iAftertreatmentType == 0) {
		//【1】无后续处理
		FinalMagnitudeImage = EdgeMagnitudeImage.clone();
		return true;
	}
	else if (m_iAftertreatmentType < 0) {
		//【2】全像素峰值阈值处理
		cv::Rect rect = this->maskrect.Trans();
		FinalMagnitudeImage = cv::Mat::zeros(EdgeMagnitudeImage.size(), EdgeMagnitudeImage.type());
		//开始分割处理
		for (int i = 0; i < height; i++) {
			const uchar* dataEdgeMagnitudeImage = EdgeMagnitudeImage.ptr<uchar>(i);
			uchar* dataFinalMagnitudeImage = FinalMagnitudeImage.ptr<uchar>(i);
			for (int j = 0; j < width; j++) {
				if (dataEdgeMagnitudeImage[j] > this->m_dFullPixelThreshold) {
					dataFinalMagnitudeImage[j] = 255;
				}
			}
		}
		return true;
	}
	else {
		//【3】滞后阈值处理
		uchar grayinputnow;
		FinalMagnitudeImage = cv::Mat::zeros(EdgeMagnitudeImage.size(), EdgeMagnitudeImage.type());
		for (int i = 1; i < height - 1; i++) {
			const uchar* datar_ImageResultSobel = EdgeMagnitudeImage.ptr<uchar>(i);
			uchar* datar_ImageResult = FinalMagnitudeImage.ptr<uchar>(i);
			for (int j = 1; j < width - 1; j++) {
				{
					grayinputnow = datar_ImageResultSobel[j];
					if (grayinputnow < this->m_dHysteresisThresholdLow) {
						//小于最低阈值则为0
						datar_ImageResult[j] = this->m_dHysteresisNonEdgeGrayval;
						continue;
					}
					if (grayinputnow >= this->m_dHysteresisThresholdHigh) {
						//大于最高阈值为255
						datar_ImageResult[j] = this->m_dHysteresisEdgeGrayval;
						continue;
					}
					if (grayinputnow >= m_dHysteresisThresholdLow && grayinputnow < m_dHysteresisThresholdHigh)
					{
						//介于其间
						int flag{ 0 };
						datar_ImageResult[j] = this->m_dHysteresisNonEdgeGrayval;
						for (int m = 0; m < Neighbers8.size(); m++)
						{
							if (EdgeMagnitudeImage.at<uchar>(cv::Point(j, i) + Neighbers8[m]) > m_dHysteresisThresholdHigh) {
								datar_ImageResult[j] = this->m_dHysteresisEdgeGrayval;
								break;
							}
						}
					}
				}

			}
		}
		return true;
	}
	return false;
}



//【4】
void SobelEdgeTool::Sobelfilter(cv::Mat &src,cv::Mat& result,int  flag) {//flag<0:Gx;flag ==0: G;flag >0:Gy
	int rows = src.rows;
	int cols = src.cols;

	double dx = 0, dy = 0;
	result = cv::Mat::zeros(rows, cols, CV_8UC1);
	double v = 0, vx, vy;
	if (flag == 0) {
		//[1]x/y方向
		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < cols; j++) {
				v = 0;
				if (i == 0 || j == 0 || i == rows - 1 || j == cols - 1) {
					result.at<uchar>(i, j) = 0;
				}
				else {
					dx = src.at<uchar>(i - 1, j + 1) - src.at<uchar>(i - 1, j - 1)
						+ 2 * src.at<uchar>(i, j + 1) - 2 * src.at<uchar>(i, j - 1) +
						src.at<uchar>(i + 1, j + 1) - src.at<uchar>(i + 1, j - 1);
					dy = src.at<uchar>(i + 1, j - 1) - src.at<uchar>(i - 1, j - 1)
						+ 2 * src.at<uchar>(i + 1, j) - 2 * src.at<uchar>(i - 1, j) +
						src.at<uchar>(i + 1, j + 1) - src.at<uchar>(i - 1, j + 1);
					v = abs(dx) + abs(dy); //G = |Gx| + |Gy|
					v = fmax(v, 0);
					v = fmin(v, 255);
					result.at<uchar>(i, j) = (uchar)v;
				}
			}
		}
	}
	else if (flag < 0) {
		//[2]x方向
		for (int i = 0; i < rows; i++) { // 水平方向
			for (int j = 0; j < cols; j++) {
				vx = 0;
				if (i == 0 || j == 0 || i == rows - 1 || j == cols - 1)
					result.at<uchar>(i, j) = 0;
				else {
					dx = src.at<uchar>(i - 1, j + 1) - src.at<uchar>(i - 1, j - 1)
						+ 2 * src.at<uchar>(i, j + 1) - 2 * src.at<uchar>(i, j - 1) +
						src.at<uchar>(i + 1, j + 1) - src.at<uchar>(i + 1, j - 1);
					vx = abs(dx);
					vx = fmax(vx, 0); vx = fmin(vx, 255);
					result.at<uchar>(i, j) = (uchar)vx;
				}
			}
		}
	}
	else {
		//[3]y方向
		for (int i = 0; i < rows; i++) {// 垂直方向
			for (int j = 0; j < cols; j++) {
				vy = 0;
				if (i == 0 || j == 0 || i == rows - 1 || j == cols - 1)
					result.at<uchar>(i, j) = 0;
				else {
					dy = src.at<uchar>(i + 1, j - 1) - src.at<uchar>(i - 1, j - 1)
						+ 2 * src.at<uchar>(i + 1, j) - 2 * src.at<uchar>(i - 1, j) +
						src.at<uchar>(i + 1, j + 1) - src.at<uchar>(i - 1, j + 1);
					vy = abs(dy);
					vy = fmax(vy, 0); vx = fmin(vy, 255);
					result.at<uchar>(i, j) = (uchar)vy;
				}
			}
		}
	}
}



//【模式2】c++端截小图，c#直接接收不做其他处理

//void SobelEdgeTool::Sobelfilter_angle(cv::Mat &imageinput, cv::Mat& result,cv::Mat& resultangle) {
//	if (imageinput.channels() != 1) {
//		return;
//	}
//	//
//	double dx = 0, dy = 0;
//	//result = cv::Mat::zeros(imageinput.size(), CV_8UC1);
//	double v = 0, vx, vy;
//	//
//	//Rect rect = boundingRect(ImageMask);
//	//开始sobel处理
//	cv::Rect rect_range= this->maskrect.Trans();
//	if (rect_range.x>=1) {
//		rect_range.x -= 1;
//		rect_range.width += 1;
//	}
//	if (rect_range.x+rect_range.width <= imageinput.cols-2) {
//		rect_range.width +=1;
//	}
//	if (rect_range.y >= 1) {
//		rect_range.y -= 1;
//		rect_range.height += 1;
//	}
//	if (rect_range.y+rect_range.height <= imageinput.rows - 2) {
//		rect_range.height += 1;
//	}
//	//
//	Mat input = imageinput(rect_range).clone();
//	//[1]
//	//IM_SobelTable_Gray_sqrt_SSE(input.data, result.data, input.cols, input.rows, input.step);
//	//[2]
//	//IM_SobelTable_Gray_abs_SSE(input.data, result.data, input.cols, input.rows, input.step);
//	//[3]
//	//IM_SobelTable_Gray_abs_AVX(input.data, result.data, input.cols, input.rows, input.step);
//
//	//
//	Mat result_x = cv::Mat(input.size(), input.type());
//	Mat result_y = cv::Mat(input.size(), input.type());
//	IM_SobelTable_Gray_abs_SSE(input.data, result_x.data, result_y.data, input.cols, input.rows, input.step);
//
//	//【计算角度图像】
//    //[实现1]
//	//result_x.convertTo(result_x,CV_32F);
//	//result_y.convertTo(result_y, CV_32F);
//	//cv::cartToPolar(result_x(cv::Rect(1, 1, input.cols - 2, input.rows - 2)), result_y(cv::Rect(1, 1, input.cols - 2, input.rows - 2)), result,resultangle,true);
//	//result.convertTo(result, CV_8U);
//	//resultangle.convertTo(resultangle, CV_8U);
//	//[实现2]
//	__m128 two =  _mm_set1_ps(2.0f);
//	result = Mat(input.rows - 2, input.cols - 2, input.type());
//	resultangle = Mat(input.rows - 2, input.cols - 2, input.type());
//	int height = result.rows;
//	int width = result.cols;
//	for (int r = 0; r < height;r++) {
//		uchar* gxdata = result_x.ptr<uchar>(r + 1);
//		uchar* gydata = result_y.ptr<uchar>(r + 1);
//		//
//		uchar* resultdata = result.ptr<uchar>(r);
//		uchar* resultangledata = resultangle.ptr<uchar>(r);
//		__m128i m128iZero = _mm_setzero_si128();
//		//
//		int c;
//		for (c = 0; c < width-5; c+=4) {
//			__m128 gx_float = _mm_cvtepi32_ps(_mm_unpacklo_epi16(_mm_unpacklo_epi8(_mm_loadu_si32((__m128i*)(gxdata + c + 1)), m128iZero), m128iZero));
//			/*__m128i gx = _mm_shuffle_epi8(_mm_loadu_si128((__m128i *)(gxdata + c + 1)), _mm_setr_epi8(0, -1, -1, -1,1, -1, -1, -1,2, -1, -1, -1, 3, -1, -1, -1));
//			__m128 gx_float = _mm_cvtepi32_ps(gx);*/
//			__m128 gy_float = _mm_cvtepi32_ps(_mm_unpacklo_epi16(_mm_unpacklo_epi8(_mm_loadu_si32((__m128i*)(gydata + c + 1)), m128iZero), m128iZero));
//			/*__m128i gy = _mm_shuffle_epi8(_mm_loadu_si128((__m128i *)(gydata + c + 1)), _mm_setr_epi8(0, -1, -1, -1, 1, -1, -1, -1, 2, -1, -1, -1, 3, -1, -1, -1));
//			__m128 gy_float = _mm_cvtepi32_ps(gy);*/
//			//
//			_mm_atan_f32(gy_float, gx_float, (resultangledata + c));
//			//
//			__m128 r_float = _mm_div_ps(_mm_sqrt_ps(_mm_add_ps(_mm_mul_ps(gx_float, gx_float), _mm_mul_ps(gy_float, gy_float))), two);
//			__m128i r_int = _mm_cvttps_epi32(r_float);
//			__m128i r_uchar = _mm_shuffle_epi8(r_int, _mm_setr_epi8(0, 4, 8, 12, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1));
//			//
//			_mm_storeu_si128((__m128i*)(resultdata+c), r_uchar);
//		}
//		for (; c < width; c++) {
//			int gx = gxdata[c + 1];
//			int gy = gydata[c + 1];
//			resultdata[c] = sqrt(gx*gx + gy * gy)/2;
//			resultangledata[c] = (atan2(gy, gx) + PI)*255.f / (PI * 2);
//		}
//	}
//
//	cv::normalize(resultangle, resultangle, 0,255, cv::NORM_MINMAX);
//	//result = Mat(input.rows - 2, input.cols - 2, input.type());
//	//resultangle = Mat(input.rows - 2, input.cols - 2, input.type());
//	//int height = result.rows;
//	//int width = result.cols;
//	//int gx, gy;
//	//for (int r = 0; r < height;r++) {
//	//	uchar* resultdata = result.ptr<uchar>(r);
//	//	uchar* resultangledata = resultangle.ptr<uchar>(r);
//	//	//
//	//	uchar* gxdata = result_x.ptr<uchar>(r+1);
//	//	uchar* gydata = result_y.ptr<uchar>(r+1);
//	//	//
//	//	for (int c = 0; c < width; c++) {
//	//		gx = gxdata[c + 1];
//	//		gy = gydata[c + 1];
//	//		resultdata[c] = sqrt(gx*gx+gy*gy)/2;
//	//		resultangledata[c] = RAD2DEG(atan2(gy, gx));
//	//	}
//	//}
//}



inline float  _mm_extract_pf(__m128 a, int Index)
{
	int V = 0;
	if (Index == 0)
		V = _mm_extract_ps(a, 0);
	else if (Index == 1)
		V = _mm_extract_ps(a, 1);
	else if (Index == 2)
		V = _mm_extract_ps(a, 2);
	else
		V = _mm_extract_ps(a, 3);
	return *((float *)&(V));
}








 __m128 SobelEdgeTool::_mm_atan_f32_return(const __m128 &y, const __m128 & x)
{

	// 求绝对值
	__m128 m128AbsX = _mm_andnot_ps(m128SignMask, x);
	__m128 m128AbsY = _mm_andnot_ps(m128SignMask, y);

	// 求最大最小值
	__m128 m128MaxXY = _mm_max_ps(m128AbsX, m128AbsY);
	__m128 m128MinXY = _mm_min_ps(m128AbsX, m128AbsY);

	// 计算C C^2 以及 a
	__m128 m128C = _mm_div_ps(m128MinXY, _mm_add_ps(m128MaxXY, m128Epsilon));
	__m128 m128C2 = _mm_mul_ps(m128C, m128C);
	__m128 m128A;
	m128A = _mm_add_ps(_mm_mul_ps(m128P7, m128C2), m128P5);
	m128A = _mm_add_ps(_mm_mul_ps(m128A, m128C2), m128P3);
	m128A = _mm_add_ps(_mm_mul_ps(m128A, m128C2), m128P1);
	m128A = _mm_mul_ps(m128A, m128C);

	// 代替if(ax >= ay)
	__m128 m128LessThan1 = _mm_and_ps(_mm_cmplt_ps(m128AbsX, m128AbsY), m128SignMask1);
	__m128 m128LessThan2 = _mm_add_ps(m128LessThan1, m128One);
	m128A = _mm_add_ps(_mm_mul_ps(m128LessThan1, m128PI4), _mm_mul_ps(m128LessThan2, m128A));

	// 代替 if(x < 0) 以及 if(y < 0)
	__m128 m128XLessThan01 = _mm_and_ps(_mm_cmplt_ps(x, m128Zero), m128One);
	__m128 m128XLessThan0 = _mm_and_ps(_mm_cmplt_ps(x, m128Zero), m128Futwo);
	__m128 m128YLessThan0 = _mm_and_ps(_mm_cmplt_ps(y, m128Zero), m128Futwo);
	m128XLessThan0 = _mm_add_ps(m128XLessThan0, m128One);
	m128YLessThan0 = _mm_add_ps(m128YLessThan0, m128One);
	m128A = _mm_add_ps(_mm_mul_ps(m128XLessThan01, m128PI), _mm_mul_ps(m128XLessThan0, m128A));
	m128A = _mm_mul_ps(m128YLessThan0, m128A);
	m128A = _mm_add_ps(m128A, m128PI);
	m128A = _mm_mul_ps(m128A, m128Step);

	return m128A;
}


 void SobelEdgeTool::Sobelfilter_angle(cv::Mat &imageinput, cv::Mat& result, cv::Mat& resultangle) {
	 if (this->IfAVXsurpport) {
		 this->Sobelfilter_angle_AVX(imageinput, result, resultangle);
	 }
	 else {
		 this->Sobelfilter_angle_SSE(imageinput, result, resultangle);
	 }
 }



void SobelEdgeTool::Sobelfilter_angle_SSE(cv::Mat &imageinput, cv::Mat& result, cv::Mat& resultangle) {
	if (imageinput.channels() != 1) {
		return;
	}
	//
	double start1 = static_cast<double>(cv::getTickCount());



	double dx = 0, dy = 0;
	double v = 0, vx, vy;
	//
	//开始sobel处理
	cv::Mat input;
	if (this->flagMask == 0) {
		input = imageinput;
	}
	else {
		cv::Rect rect_range = this->maskrect.Trans();
		if (rect_range.x >= 1) {
			rect_range.x -= 1;
			rect_range.width += 1;
		}
		if (rect_range.x + rect_range.width <= imageinput.cols - 2) {
			rect_range.width += 1;
		}
		if (rect_range.y >= 1) {
			rect_range.y -= 1;
			rect_range.height += 1;
		}
		if (rect_range.y + rect_range.height <= imageinput.rows - 2) {
			rect_range.height += 1;
		}
		//
		input = imageinput(rect_range).clone();
	}
	cv::Mat result_x = cv::Mat(input.size(), CV_16SC1);
	cv::Mat result_y = cv::Mat(input.size(), CV_16SC1);


	time1 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());


	//
	IM_SobelTable_Gray_abs_SSE(input.data, result_x.ptr<short int>(0), result_y.ptr<short int>(0), input.cols, input.rows, input.step);



	time2 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());


	//【计算结果图像】
	__m128 four = _mm_set1_ps(4.0f);
	__m128i m128iZero = _mm_setzero_si128();
	const __m128 threshold = _mm_set1_ps(1e-5f);      // 全部设置为 1e-5
	const __m128 default_value = _mm_set1_ps(128.0f); // 全部设置为 128
	const __m128 zero = _mm_setzero_ps();             // 全部设置为 0
	const __m128 max_value = _mm_set1_ps(255.0f);     // 全部设置为 255
	//
	result = cv::Mat(input.rows - 2, input.cols - 2, input.type());
	resultangle = cv::Mat(input.rows - 2, input.cols - 2, input.type());
	//
	int height = result.rows;
	int width = result.cols;
	//
	float stepangle = (256.0 / (PI * 2));
	alignas(16) int temp[8]; // 用于存储转换后的整数
//#pragma omp parallel for private(temp)
	for (int r = 0; r < height; r++) {
		short int * gxdata = result_x.ptr<short int>(r + 1);
		short int * gydata = result_y.ptr<short int>(r + 1);
		//
		uchar* resultdata = result.ptr<uchar>(r);
		uchar* resultangledata = resultangle.ptr<uchar>(r);
		//
		int c = 0;
		for (; c < width-5; c+=4) {
			__m128i gx_s = _mm_loadu_si128((__m128i*)(gxdata + c + 1));
			__m128i gy_s = _mm_loadu_si128((__m128i*)(gydata + c + 1));
			//
			__m128 gx_float = _mm_cvtepi32_ps(_mm_cvtepi16_epi32(gx_s));
			__m128 gy_float = _mm_cvtepi32_ps(_mm_cvtepi16_epi32(gy_s));
			//【1】梯度图
			__m128 r_float = _mm_div_ps(_mm_sqrt_ps(_mm_add_ps(_mm_mul_ps(gx_float, gx_float), _mm_mul_ps(gy_float, gy_float))), four);
			__m128i r_int = _mm_cvttps_epi32(r_float);
			__m128i r_uchar = _mm_shuffle_epi8(r_int, movesobel);
			//
			_mm_storeu_si128((__m128i*)(resultdata+c), r_uchar);
			//【2】角度图
			__m128 arctan_float = _mm_atan_f32_return(gy_float, gx_float);
		
			//// [实现1]
			//float gy0 = _mm_extract_pf(gy_float, 0);
			//float gy1 = _mm_extract_pf(gy_float, 1);
			//float gy2 = _mm_extract_pf(gy_float, 2);
			//float gy3 = _mm_extract_pf(gy_float, 3);
			//if (abs(gy0) < 1e-5) {
			//	resultangledata[c] = 128;
			//}
			//else {
			//	float a0 = _mm_extract_pf(arctan_float, 0);
			//	resultangledata[c] = max(0, min(255, (int)a0));
			//}
			////
			//if (abs(gy1) < 1e-5) {
			//	resultangledata[c + 1] = 128;
			//}
			//else {
			//	float a1 = _mm_extract_pf(arctan_float, 1);
			//	resultangledata[c + 1] = max(0, min(255, (int)a1));
			//}
			////
			//if (abs(gy2) < 1e-5) {
			//	resultangledata[c + 2] = 128;
			//}
			//else {
			//	float a2 = _mm_extract_pf(arctan_float, 2);
			//	resultangledata[c + 2] = max(0, min(255, (int)a2));
			//}
			//if (abs(gy3) < 1e-5) {
			//	resultangledata[c + 3] = 128;
			//}
			////
			//else {
			//	float a3 = _mm_extract_pf(arctan_float, 3);
			//	resultangledata[c + 3] = max(0, min(255, (int)a3));
			//}
		
			// [实现2]
			__m128 abs_gy = _mm_andnot_ps(_mm_set1_ps(-0.0f), gy_float); 
			__m128 mask = _mm_cmplt_ps(abs_gy, threshold);
			__m128 result_float = _mm_blendv_ps(arctan_float, default_value, mask);
			result_float = _mm_max_ps(zero, _mm_min_ps(max_value, result_float));
			__m128i result_int = _mm_cvtps_epi32(result_float); 
			alignas(16) int temp[4]; // 用于存储转换后的整数
			_mm_storeu_si128((__m128i*)temp, result_int);
			for (int i = 0; i < 4; ++i) {
				resultangledata[c + i] = static_cast<uint8_t>(temp[i]);
			}
		}

		for (; c < width; c++) {
			short int  gx = gxdata[c + 1];
			short int  gy = gydata[c + 1];
			resultdata[c] = sqrt(gx*gx + gy * gy) / 4;
			//
			float angletemp;
			if (abs(gy) < 1e-5) {
				resultangledata[c] = 128;
			}
			else {
				float angletemp = (atan2(gy, gx) + PI) * stepangle;
				resultangledata[c] = max(0, min(255, (int)angletemp));
			}
		}
	}



	time3 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());
}



void SobelEdgeTool::Sobelfilter(cv::Mat &imageinput, cv::Mat& maskdilate, cv::Mat& result) {
	if (imageinput.channels() != 1) {
		return;
	}
	//
	double dx = 0, dy = 0;
	//result = cv::Mat::zeros(imageinput.size(), CV_8UC1);
	double v = 0, vx, vy;
	//
	//Rect rect = boundingRect(ImageMask);
	//开始sobel处理
	cv::Mat input = imageinput(this->maskrect.Trans()).clone();
	result = cv::Mat::zeros(input.size(), input.type());
	//[1]
	//IM_SobelTable_Gray_sqrt_SSE(input.data, result.data, input.cols, input.rows, input.step);

	//[2]
	IM_SobelTable_Gray_abs_SSE(input.data, result.data, input.cols, input.rows, input.step);

	//[3]
	//IM_SobelTable_Gray_abs_AVX(input.data, result.data, input.cols, input.rows, input.step);

	//[4]
	//Mat result_x = cv::Mat::zeros(input.size(), input.type());
	//Mat result_y = cv::Mat::zeros(input.size(), input.type());
	//IM_SobelTable_Gray_abs_SSE(input.data, result_x.data, result_y.data, input.cols, input.rows, input.step);
	//result = (result_x+result_y)/ 2;
}



//【5】
bool SobelEdgeTool::IfEightNeighbor(int x, int y) {
	cv::Point p_now(x, y);
	if (this->ImageMaskCut.at<uchar>(p_now + RT) != 0) {
		return true;
	}
	if (this->ImageMaskCut.at<uchar>(p_now + R) != 0) {
		return true;
	}
	if (this->ImageMaskCut.at<uchar>(p_now + RB) != 0) {
		return true;
	}
	if (this->ImageMaskCut.at<uchar>(p_now + B) != 0) {
		return true;
	}
	if (this->ImageMaskCut.at<uchar>(p_now + LB) != 0) {
		return true;
	}
	if (this->ImageMaskCut.at<uchar>(p_now + L) != 0) {
		return true;
	}
	if (this->ImageMaskCut.at<uchar>(p_now + LT) != 0) {
		return true;
	}
	if (this->ImageMaskCut.at<uchar>(p_now + T) != 0) {
		return true;
	}
	return false;
}






bool SobelEdgeTool::intersection(cv::Mat &input, cv::Mat &mask, cv::Mat &result) {
	//【1】
	//if (input.size()!= mask.size()) {
	//	return false;
 //   }
	//result = cv::Mat::zeros(input.size(), input.type());
	////
	//cv::Rect rect = boundingRect(mask);
	////
	//for (int r = rect.y; r < rect.y+ rect.height;r++) {
	//	uchar* maskData = mask.ptr<uchar>(r);
	//	for (int c = rect.x;c < rect.x+ rect.width; c++) {
	//		if (maskData[c] != 0) {
	//			result.at<uchar>(r, c) = input.at<uchar>(r, c);
	//		}
	//	}
	//}

	//【2】
	if (input.size() != mask.size()) {
		return false;
	}
	result = cv::Mat::zeros(input.size(), input.type());
	for (int r = 0; r < mask.rows; r++) {
		uchar* maskData = mask.ptr<uchar>(r);
		for (int c = 0; c < mask.cols; c++) {
			if (maskData[c] != 0) {
				result.at<uchar>(r, c) = input.at<uchar>(r, c);
			}
		}
	}

	return true;
}






bool SobelEdgeTool::intersection(cv::Mat &input, cv::Mat &mask) {
	if (input.size() != mask.size()) {
		return false;
	}
	for (int r = 0; r < mask.rows; r++) {
		uchar* maskData = mask.ptr<uchar>(r);
		for (int c = 0; c < mask.cols; c++) {
			if (maskData[c] == 0) {
				input.at<uchar>(r, c) = 0;
			}
		}
	}

	return true;
}