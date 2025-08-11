#include"pch.h"
#include"IPOneImageTool.h"
#include <Eigen/Dense>
#include <Eigen/Geometry>
#include <Eigen/Core>
#define PI 3.1415926
#define DEG2RAD(x) ((x)*3.1415926/180.)  //角度转弧度
#define RAD2DEG(x) ((x)*180./3.1415926)  //弧度转角度 
#define ACCURACY 1.401298E-45f

using namespace Eigen;




//////////////////////////////////////////////////////////////////////////////////////////////////////【康耐视对齐版本】
	//【1】加减常数
void IPOneImageAddSubtractConstant::SetParametersAddSubtractConstant(ParametersAddSubtractConstant params) {
	this->ConstantValue_AddSubtractConstant = params.ConstantValue;
	this->ConstantPlane0Value_AddSubtractConstant = params.ConstantPlane0Value;
	this->ConstantPlane1Value_AddSubtractConstant = params.ConstantPlane1Value;
	this->ConstantPlane2Value_AddSubtractConstant = params.ConstantPlane2Value;
	this->OverflowMode_AddSubtractConstant = params.OverflowMode; //0:截断 1：溢出
	this->OutputDepth_AddSubtractConstant = params.OutputDepth;
	this->InputDepth_AddSubtractConstant = params.InputDepth;
	return;
}

bool IPOneImageAddSubtractConstant::RunIPOneImageAddSubtractConstant(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}
	//
	if (imageinput.channels() == 1) {
		if (this->InputDepth_AddSubtractConstant == 0 && this->OutputDepth_AddSubtractConstant == 0) {
			//输入8grey,输出8grey
			imageresult = cv::Mat(imageinput.size(), CV_8UC1);
			int height = imageinput.rows;
			int width = imageinput.cols;

			////【实现1】
			//for (int r = 0; r < height; r++) {
			//	uchar* imageinput_data = imageinput.ptr<uchar>(r);
			//	uchar* imageresult_data = imageresult.ptr<uchar>(r);
			//	for (int c = 0; c < width; c++) {
			//		if (this->OverflowMode_AddSubtractConstant == 0) {
			//			imageresult_data[c] = min(max(int(imageinput_data[c] + this->ConstantValue_AddSubtractConstant), 0), 255);
			//		}
			//		else {
			//			imageresult_data[c] = int(imageinput_data[c] + this->ConstantValue_AddSubtractConstant);
			//		}
			//	}
			//}

			//【实现2】
			int constantvalue = round(this->ConstantValue_AddSubtractConstant);
			__m128i Constant = _mm_set1_epi16(constantvalue);
			//
			for (int r = 0; r < height; r++) {
				uchar* imageinput_data = imageinput.ptr<uchar>(r);
				uchar* imageresult_data = imageresult.ptr<uchar>(r);
				int c = 0;
				for (; c < width-7; c+=8) {
					__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data + c));
					__m128i p1aL_input_8i = _mm_shuffle_epi8(p1aL_input, move1);
					__m128i addiresult_8i = _mm_add_epi16(p1aL_input_8i, Constant);

					if (this->OverflowMode_AddSubtractConstant == 0) {
						__m128i result = _mm_shuffle_epi8(_mm_min_epi16(highs, _mm_max_epi16(lows, addiresult_8i)), move2);
						_mm_storeu_si128((__m128i *)(imageresult_data + c), result);
					}
					else {

						__m128i result = _mm_shuffle_epi8(_mm_sub_epi16(addiresult_8i, _mm_slli_epi16(_mm_srli_epi16(addiresult_8i, 8), 8)), move2);
						_mm_storeu_si128((__m128i *)(imageresult_data + c), result);
					}
				}
				//
				for (int c = 0; c < width; c++) {
					if (this->OverflowMode_AddSubtractConstant == 0) {
						imageresult_data[c] = min(max(int(imageinput_data[c] + this->ConstantValue_AddSubtractConstant), 0), 255);
					}
					else {
						imageresult_data[c] = int(imageinput_data[c] + this->ConstantValue_AddSubtractConstant);
					}

				}
			}

		}
		else if (this->InputDepth_AddSubtractConstant == 0 && this->OutputDepth_AddSubtractConstant == 1) {
			//输入8grey,输出16grey
			imageresult = cv::Mat(imageinput.size(), CV_16UC1);
			int height = imageinput.rows;
			int width = imageinput.cols;
			for (int r = 0; r < height; r++) {
				uchar* imageinput_data = imageinput.ptr<uchar>(r);
				ushort* imageresult_data = imageresult.ptr<ushort>(r);
				for (int c = 0; c < width; c++) {
					if (this->OverflowMode_AddSubtractConstant == 0) {
						imageresult_data[c] = min(max(int(imageinput_data[c] + this->ConstantValue_AddSubtractConstant), 0), 65535);
					}
					else {
						imageresult_data[c] = int(imageinput_data[c] + this->ConstantValue_AddSubtractConstant);
					}

				}
			}
		}
		else if (this->InputDepth_AddSubtractConstant == 1 && this->OutputDepth_AddSubtractConstant == 0) {
			//输入16grey,输出8grey
			imageresult = cv::Mat(imageinput.size(), CV_8UC1);
			int height = imageinput.rows;
			int width = imageinput.cols;
			for (int r = 0; r < height; r++) {
				ushort* imageinput_data = imageinput.ptr<ushort>(r);
				uchar* imageresult_data = imageresult.ptr<uchar>(r);
				for (int c = 0; c < width; c++) {
					if (this->OverflowMode_AddSubtractConstant == 0) {
						imageresult_data[c] = min(max(int(imageinput_data[c] + this->ConstantValue_AddSubtractConstant), 0), 255);
					}
					else {
						imageresult_data[c] = int(imageinput_data[c] + this->ConstantValue_AddSubtractConstant);
					}

				}
			}
		}
		else {
			//输入16grey,输出16grey
			imageresult = cv::Mat(imageinput.size(), CV_16UC1);
			int height = imageinput.rows;
			int width = imageinput.cols;
			for (int r = 0; r < height; r++) {
				ushort* imageinput_data = imageinput.ptr<ushort>(r);
				ushort* imageresult_data = imageresult.ptr<ushort>(r);
				for (int c = 0; c < width; c++) {
					if (this->OverflowMode_AddSubtractConstant == 0) {
						imageresult_data[c] = min(max(int(imageinput_data[c] + this->ConstantValue_AddSubtractConstant), 0), 65535);
					}
					else {
						imageresult_data[c] = int(imageinput_data[c] + this->ConstantValue_AddSubtractConstant);
					}
				}
			}
		}
	}
	else {
		//彩色图像
		imageresult = cv::Mat(imageinput.size(), imageinput.type());
		int height = imageinput.rows;
		int width = imageinput.cols;
		//
		for (int r = 0; r < height; r++) {
			cv::Vec3b* imageinput_data = imageinput.ptr<cv::Vec3b>(r);
			cv::Vec3b* imageresult_data = imageresult.ptr<cv::Vec3b>(r);
			for (int c = 0; c < width; c++) {
				if (this->OverflowMode_AddSubtractConstant == 0) {
					imageresult_data[c][0] = min(max(int(imageinput_data[c][0] + this->ConstantPlane0Value_AddSubtractConstant), 0), 255);
					imageresult_data[c][1] = min(max(int(imageinput_data[c][1] + this->ConstantPlane1Value_AddSubtractConstant), 0), 255);
					imageresult_data[c][2] = min(max(int(imageinput_data[c][2] + this->ConstantPlane2Value_AddSubtractConstant), 0), 255);
				}
				else {
					imageresult_data[c][0] = int(imageinput_data[c][0] + this->ConstantPlane0Value_AddSubtractConstant);
					imageresult_data[c][1] = int(imageinput_data[c][1] + this->ConstantPlane1Value_AddSubtractConstant);
					imageresult_data[c][2] = int(imageinput_data[c][2] + this->ConstantPlane2Value_AddSubtractConstant);
				}
			}
		}
	}
	return true;
}









//【2】卷积3*3
void IPOneImageConvolve3x3::SetParametersConvolve3x3(ParametersConvolve3x3 params) {
	this->kernal_Convolve3x3 = cv::Mat(3, 3, CV_32FC1);
	for (int i = 0; i < 9; i++) {
		this->kernal_Convolve3x3.at<float>(i / 3, i % 3) = params.kernaldata[i];
	}
	this->KernelOriginl_Convolve3x3 = params.KernelOriginl;   //0:NW 1:N 2:NE 3:W 4:C 5:E 6:SW 7:S 8:SE
	this->InputDepth_Convolve3x3 = params.InputDepth;
	return;
}


bool filter3x3_8grey(cv::Mat& imageinput, cv::Mat& imageoutput, cv::Mat& kernal, cv::Point anchor) {
	imageoutput = cv::Mat(imageinput.rows-kernal.rows+1, imageinput.cols - kernal.cols + 1,CV_8UC1);
	//
	int height = imageoutput.rows;
	int width = imageoutput.cols;
	double grayval;
	//
	uchar *firstline = imageinput.ptr<uchar>(0);
	uchar *secondline = imageinput.ptr<uchar>(0);
	uchar *thirdline = imageinput.ptr<uchar>(1);
	//
	float* kernalelement = new float[9];
	for (int r = 0; r < kernal.rows; r++) {
		for (int c = 0; c < kernal.cols; c++) {
			kernalelement[r*kernal.cols + c] = (kernal.at<float>(r, c));
		}
	}
	//
	for (int r = 0; r < height;r++) {
		uchar* imageoutputdata = imageoutput.ptr<uchar>(r);
		//
		firstline = secondline;
		secondline = thirdline;
		thirdline = imageinput.ptr<uchar>(r + 2);
		//
		for (int c = 0; c < width; c++) {
			//
			grayval = 0;
			//
			grayval += (kernalelement[0] * firstline[c + 0]);
			grayval += (kernalelement[1] * firstline[c + 1]);
			grayval += (kernalelement[2] * firstline[c + 2]);
			grayval += (kernalelement[3] * secondline[c + 0]);
			grayval += (kernalelement[4] * secondline[c + 1]);
			grayval += (kernalelement[5] * secondline[c + 2]);
			grayval += (kernalelement[6] * thirdline[c + 0]);
			grayval += (kernalelement[7] * thirdline[c + 1]);
			grayval += (kernalelement[8] * thirdline[c + 2]);
			//
			imageoutputdata[c] = grayval;
		}
	}
	//
	delete[] kernalelement;
	return true;
}


bool filter3x3_16grey(cv::Mat& imageinput, cv::Mat& imageoutput, cv::Mat& kernal, cv::Point anchor) {
	imageoutput = cv::Mat(imageinput.rows - kernal.rows + 1, imageinput.cols - kernal.cols + 1, CV_16UC1);
	//
	int height = imageoutput.rows;
	int width = imageoutput.cols;
	double grayval;
	//
	ushort *firstline = imageinput.ptr<ushort>(0);
	ushort *secondline = imageinput.ptr<ushort>(0);
	ushort *thirdline = imageinput.ptr<ushort>(1);
	//
	float* kernalelement = new float[9];
	for (int r = 0; r < kernal.rows; r++) {
		for (int c = 0; c < kernal.cols; c++) {
			kernalelement[r*kernal.cols + c] = (kernal.at<float>(r, c));
		}
	}
	//
	for (int r = 0; r < height; r++) {
		ushort* imageoutputdata = imageoutput.ptr<ushort>(r);
		//
		firstline = secondline;
		secondline = thirdline;
		thirdline = imageinput.ptr<ushort>(r + 2);
		//
		for (int c = 0; c < width; c++) {
			//
			 grayval = 0;
			//
			grayval += (kernalelement[0] * firstline[c + 0]);
			grayval += (kernalelement[1] * firstline[c + 1]);
			grayval += (kernalelement[2] * firstline[c + 2]);
			grayval += (kernalelement[3] * secondline[c + 0]);
			grayval += (kernalelement[4] * secondline[c + 1]);
			grayval += (kernalelement[5] * secondline[c + 2]);
			grayval += (kernalelement[6] * thirdline[c + 0]);
			grayval += (kernalelement[7] * thirdline[c + 1]);
			grayval += (kernalelement[8] * thirdline[c + 2]);
			//
			imageoutputdata[c] = grayval;
		}
	}
	//
	delete[] kernalelement;
	return true;
}


bool filter3x3_24color(cv::Mat& imageinput, cv::Mat& imageoutput, cv::Mat& kernal, cv::Point anchor) {
	imageoutput = cv::Mat(imageinput.rows - kernal.rows + 1, imageinput.cols - kernal.cols + 1, CV_8UC3);
	//
	int height = imageoutput.rows;
	int width = imageoutput.cols;
	double grayval;
	//
	cv::Vec3b *firstline = imageinput.ptr<cv::Vec3b>(0);
	cv::Vec3b *secondline = imageinput.ptr<cv::Vec3b>(0);
	cv::Vec3b *thirdline = imageinput.ptr<cv::Vec3b>(1);
	//
	float* kernalelement = new float[9];
	for (int r = 0; r < kernal.rows; r++) {
		for (int c = 0; c < kernal.cols; c++) {
			kernalelement[r*kernal.cols + c] = (kernal.at<float>(r, c));
		}
	}
	//
	for (int r = 0; r < height; r++) {
		cv::Vec3b* imageoutputdata = imageoutput.ptr<cv::Vec3b>(r);
		//
		firstline = secondline;
		secondline = thirdline;
		thirdline = imageinput.ptr<cv::Vec3b>(r + 2);
		//
		for (int c = 0; c < width; c++) {
			//
			grayval = 0;
			grayval += (kernalelement[0] * firstline[c + 0][0]);
			grayval += (kernalelement[1] * firstline[c + 1][0]);
			grayval += (kernalelement[2] * firstline[c + 2][0]);
			grayval += (kernalelement[3] * secondline[c + 0][0]);
			grayval += (kernalelement[4] * secondline[c + 1][0]);
			grayval += (kernalelement[5] * secondline[c + 2][0]);
			grayval += (kernalelement[6] * thirdline[c + 0][0]);
			grayval += (kernalelement[7] * thirdline[c + 1][0]);
			grayval += (kernalelement[8] * thirdline[c + 2][0]);
			imageoutputdata[c][0] = grayval;
			//
			grayval = 0;
			grayval += (kernalelement[0] * firstline[c + 0][1]);
			grayval += (kernalelement[1] * firstline[c + 1][1]);
			grayval += (kernalelement[2] * firstline[c + 2][1]);
			grayval += (kernalelement[3] * secondline[c + 0][1]);
			grayval += (kernalelement[4] * secondline[c + 1][1]);
			grayval += (kernalelement[5] * secondline[c + 2][1]);
			grayval += (kernalelement[6] * thirdline[c + 0][1]);
			grayval += (kernalelement[7] * thirdline[c + 1][1]);
			grayval += (kernalelement[8] * thirdline[c + 2][1]);
			imageoutputdata[c][1] = grayval;
			//
			grayval = 0;
			grayval += (kernalelement[0] * firstline[c + 0][2]);
			grayval += (kernalelement[1] * firstline[c + 1][2]);
			grayval += (kernalelement[2] * firstline[c + 2][2]);
			grayval += (kernalelement[3] * secondline[c + 0][2]);
			grayval += (kernalelement[4] * secondline[c + 1][2]);
			grayval += (kernalelement[5] * secondline[c + 2][2]);
			grayval += (kernalelement[6] * thirdline[c + 0][2]);
			grayval += (kernalelement[7] * thirdline[c + 1][2]);
			grayval += (kernalelement[8] * thirdline[c + 2][2]);
			imageoutputdata[c][2] = grayval;
		}
	}
	//
	delete[] kernalelement;
	return true;
}



bool IPOneImageConvolve3x3::RunIPOneImageConvolve3x3(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows <3 || imageinput.cols <3 || imageinput.data == NULL) {
		return false;
	}
	//
	cv::Point anchor;
	if (this->KernelOriginl_Convolve3x3 == 0) {
		anchor.x = 0;
		anchor.y = 0;
	}
	else if (this->KernelOriginl_Convolve3x3 == 1) {
		anchor.x = 1;
		anchor.y = 0;
	}
	else if (this->KernelOriginl_Convolve3x3 == 2) {
		anchor.x = 2;
		anchor.y = 0;
	}
	else if (this->KernelOriginl_Convolve3x3 == 3) {
		anchor.x = 0;
		anchor.y = 1;
	}
	else if (this->KernelOriginl_Convolve3x3 == 4) {
		anchor.x = 1;
		anchor.y = 1;
	}
	else if (this->KernelOriginl_Convolve3x3 == 5) {
		anchor.x = 2;
		anchor.y = 1;
	}
	else if (this->KernelOriginl_Convolve3x3 == 6) {
		anchor.x = 0;
		anchor.y = 2;
	}
	else if (this->KernelOriginl_Convolve3x3 == 7) {
		anchor.x = 1;
		anchor.y = 2;
	}
	else {
		anchor.x = 2;
		anchor.y = 2;
	}

    //【1】实现方法1
	cv::filter2D(imageinput, imageresult, imageinput.depth(), this->kernal_Convolve3x3, anchor);
	imageresult = imageresult(cv::Rect(anchor.x, anchor.y, imageinput.cols - 2, imageinput.rows - 2)).clone();
	
	//【2】实现方法2
	//if (this->InputDepth_Convolve3x3 == 0) {
	//	//8grey
	//	filter3x3_8grey(imageinput, imageresult, this->kernal_Convolve3x3, anchor);
	//}
	//else if (this->InputDepth_Convolve3x3 == 1) {
	//	//16grey
	//	filter3x3_16grey(imageinput, imageresult, this->kernal_Convolve3x3, anchor);
	//}
	//else {
	//	//24color
	//	filter3x3_24color(imageinput, imageresult, this->kernal_Convolve3x3, anchor);
	//}

	return true;
}





//【3】卷积n*m(n和m由editor限制为奇数)
void IPOneImageConvolveNxM::SetParametersConvolveNxM(ParametersConvolveNxM params) {
	this->KernelHeight_ConvolveNxM = params.KernelHeight;
	this->KernelWidth_ConvolveNxM = params.KernelWidth;
	this->BoundaryMode_ConvolveNxM = params.BoundaryMode;   //1:Clipped 2:Reflected
	//
	this->InputDepth_ConvolveNxM = params.InputDepth;
	//
	this->kernal_ConvolveNxM = cv::Mat(this->KernelHeight_ConvolveNxM, this->KernelWidth_ConvolveNxM, CV_32FC1);
	int pixelsnum = this->KernelHeight_ConvolveNxM*this->KernelWidth_ConvolveNxM;
	for (int i = 0; i < pixelsnum; i++) {
		this->kernal_ConvolveNxM.at<float>(i / this->KernelWidth_ConvolveNxM, i % this->KernelWidth_ConvolveNxM) = params.kernaldata[i];
	}
	return;
}


//稳定版本

//bool filterNxM_8grey_Clipped(cv::Mat& imageinput, cv::Mat& imageoutput, cv::Mat& kernal) {
//	imageoutput = cv::Mat(imageinput.rows - kernal.rows + 1, imageinput.cols - kernal.cols + 1, CV_8UC1);
//	//
//	int height = imageoutput.rows;
//	int width = imageoutput.cols;
//	int k_height = kernal.rows;
//	int k_width = kernal.cols;
//	float grayval;
//	//
//	float* kernalelement = new float[k_height*k_width];
//	double sum = 0;
//	for (int r = 0; r < k_height; r++) {
//		for (int c = 0; c < k_width; c++) {
//			kernalelement[r*k_width + c] = kernal.at<float>(r, c);
//			sum += kernal.at<float>(r, c);
//		}
//	}
//	double Prescalefactor = 32767.0 / sum;
//	for (int i = 0; i < k_height*k_width; i++) {
//		kernalelement[i] *= Prescalefactor;
//	}
//	//
//	vector<uchar*> ucharpoints(k_height, nullptr);
//	for (int i = 0; i < k_height - 1; i++) {
//		ucharpoints[i + 1] = imageinput.ptr<uchar>(i);
//	}
//	//【查表法test】
//	float** tabel = new float*[256];
//	for (int i = 0; i < 256; ++i) {
//		tabel[i] = new float[k_height * k_width];
//		for (int j = 0; j < k_height * k_width; ++j) {
//			tabel[i][j] = kernalelement[j] * (float)(i);
//		}
//	}
//
//
//	//
//	uchar* temp = nullptr;
//	int indexkernal = 0;
//	//
//	int k_r, k_c;
//	for (int r = 0; r < height; r++) {
//		uchar* imageoutputdata = imageoutput.ptr<uchar>(r);
//		//
//		std::rotate(ucharpoints.begin(), ucharpoints.begin() + 1, ucharpoints.end());
//		ucharpoints[k_height - 1] = imageinput.ptr<uchar>(r + k_height - 1);
//		//ucharpoints.erase(ucharpoints.begin());
//		//ucharpoints.push_back(imageinput.ptr<uchar>(r + k_height - 1));
//		//
//		for (int c = 0; c < width; c++) {
//			grayval = 0;
//			indexkernal = 0;
//			for (k_r = 0; k_r < k_height; k_r++) {
//				temp = ucharpoints[k_r] + c;
//				for (k_c = 0; k_c < k_width; k_c++) {
//					////grayval += kernalelement[k_r*k_width + k_c] * imageinput.at<uchar>(r + k_r, c + k_c);
//					//grayval += kernaltemp[k_c] * temp[k_c];
//
//					grayval += tabel[temp[k_c]][indexkernal++];
//				}
//			}
//			//
//			imageoutputdata[c] = grayval / 32767;
//		}
//	}
//	//
//	delete[] tabel;
//	delete[] kernalelement;
//	return true;
//}



//bool filterNxM_8grey_Clipped(cv::Mat& imageinput, cv::Mat& imageoutput, cv::Mat& kernal) {
//	imageoutput = cv::Mat(imageinput.rows - kernal.rows + 1, imageinput.cols - kernal.cols + 1, CV_8UC1);
//	//
//	int height = imageoutput.rows;
//	int width = imageoutput.cols;
//	int k_height = kernal.rows;
//	int k_width = kernal.cols;
//	float grayval;
//	//
//	float* kernalelement = new float[k_height*k_width];
//	double sum = 0;
//	for (int r = 0; r < k_height; r++) {
//		for (int c = 0; c < k_width; c++) {
//			kernalelement[r*k_width + c] = kernal.at<float>(r, c);
//			sum += kernal.at<float>(r, c);
//		}
//	}
//	double Prescalefactor = 32767.0 / sum;
//	for (int i = 0; i < k_height*k_width; i++) {
//		kernalelement[i] *= Prescalefactor;
//	}
//	//
//	vector<uchar*> ucharpoints(k_height, nullptr);
//	for (int i = 0; i < k_height - 1; i++) {
//		ucharpoints[i + 1] = imageinput.ptr<uchar>(i);
//	}
//	//【查表法test】
//	float** tabel = new float*[256];
//	for (int i = 0; i < 256; ++i) {
//		tabel[i] = new float[k_height * k_width];
//		for (int j = 0; j < k_height * k_width; ++j) {
//			tabel[i][j] = kernalelement[j] * (float)(i);
//		}
//	}
//	//
//	uchar* temp = nullptr;
//	int indexkernal = 0;
//	//
//	int k_r, k_c;
//	for (int r = 0; r < height; r++) {
//		uchar* imageoutputdata = imageoutput.ptr<uchar>(r);
//		//
//		std::rotate(ucharpoints.begin(), ucharpoints.begin() + 1, ucharpoints.end());
//		ucharpoints[k_height - 1] = imageinput.ptr<uchar>(r + k_height - 1);
//		//
//		for (int c = 0; c < width; c++) {
//			grayval = 0;
//			indexkernal = 0;
//			for (k_r = 0; k_r < k_height; k_r++) {
//				temp = ucharpoints[k_r] + c;
//				for (k_c = 0; k_c < k_width; k_c++) {
//					grayval += tabel[temp[k_c]][indexkernal++];
//				}
//			}
//			//
//			imageoutputdata[c] = grayval / 32767;
//		}
//	}
//	//
//	delete[] tabel;
//	delete[] kernalelement;
//	return true;
//}




bool filterNxM_8grey_Clipped(cv::Mat& imageinput, cv::Mat& imageoutput, cv::Mat& kernal) {
	imageoutput = cv::Mat(imageinput.rows - kernal.rows + 1, imageinput.cols - kernal.cols + 1, CV_8UC1);
	//
	int height = imageoutput.rows;
	int width = imageoutput.cols;
	int k_height = kernal.rows;
	int k_width = kernal.cols;
	float grayval;
	//
	float* kernalelement = new float[k_height*k_width];
	double sum = 0;
	for (int r = 0; r < k_height; r++) {
		for (int c = 0; c < k_width; c++) {
			kernalelement[r*k_width + c] = kernal.at<float>(r, c);
			sum += kernal.at<float>(r, c);
		}
	}
	double Prescalefactor = 32767.0 / sum;
	for (int i = 0; i < k_height*k_width; i++) {
		kernalelement[i] *= Prescalefactor;
	}
	//
	vector<uchar*> ucharpoints(k_height, nullptr);
	for (int i = 0; i < k_height - 1; i++) {
		ucharpoints[i + 1] = imageinput.ptr<uchar>(i);
	}
	//【查表法test】
	float** tabel = new float*[256];
	for (int i = 0; i < 256; ++i) {
		tabel[i] = new float[k_height * k_width];
		for (int j = 0; j < k_height * k_width; ++j) {
			tabel[i][j] = kernalelement[j] * (float)(i);
		}
	}
	//
	uchar* temp = nullptr;
	int indexkernal = 0;
	//
	int k_r, k_c;
	for (int r = 0; r < height; r++) {
		uchar* imageoutputdata = imageoutput.ptr<uchar>(r);
		//
		std::rotate(ucharpoints.begin(), ucharpoints.begin() + 1, ucharpoints.end());
		ucharpoints[k_height - 1] = imageinput.ptr<uchar>(r + k_height - 1);
		//
		for (int c = 0; c < width; c++) {
			grayval = 0;
			indexkernal = 0;
			for (k_r = 0; k_r < k_height; k_r++) {
				temp = ucharpoints[k_r] + c;
				for (k_c = 0; k_c < k_width; k_c++) {
					grayval += tabel[temp[k_c]][indexkernal++];
				}
			}
			//
			imageoutputdata[c] = grayval / 32767;
		}
	}
	//
	for (int i = 0; i < 256; ++i) {
		delete[] tabel[i];  // 删除每个子数组
		tabel[i] = nullptr;
	}
	//
	delete[] tabel;
	delete[] kernalelement;
	return true;
}



bool filterNxM_16grey_Clipped(cv::Mat& imageinput, cv::Mat& imageoutput, cv::Mat& kernal) {
	imageoutput = cv::Mat(imageinput.rows - kernal.rows + 1, imageinput.cols - kernal.cols + 1, CV_8UC1);
	//
	int height = imageoutput.rows;
	int width = imageoutput.cols;
	int k_height = kernal.rows;
	int k_width = kernal.cols;
	double grayval;
	//
	float* kernalelement = new float[k_height*k_width];
	double sum = 0;
	for (int r = 0; r < kernal.rows; r++) {
		for (int c = 0; c < kernal.cols; c++) {
			kernalelement[r*kernal.cols + c] = (kernal.at<float>(r, c));
			sum += kernal.at<float>(r, c);
		}
	}
	double Prescalefactor = 2147483647.0 / sum;
	for (int i = 0; i < k_height*k_width; i++) {
		kernalelement[i] *= Prescalefactor;
	}
	//
	for (int r = 0; r < height; r++) {
		ushort* imageoutputdata = imageoutput.ptr<ushort>(r);
		//
		for (int c = 0; c < width; c++) {
			//
			grayval = 0;
			for (int k_r = 0; k_r < k_height; k_r++) {
				for (int k_c = 0; k_c < k_width; k_c++) {
					grayval += kernalelement[k_r*k_width + k_c] * imageinput.at<ushort>(r + k_r, c + k_c);
				}
			}
			//
			imageoutputdata[c] = grayval / 2147483647.0;
		}
	}
	//
	delete[] kernalelement;
	return true;
}


bool filterNxM_24color_Clipped(cv::Mat& imageinput, cv::Mat& imageoutput, cv::Mat& kernal) {
	imageoutput = cv::Mat(imageinput.rows - kernal.rows + 1, imageinput.cols - kernal.cols + 1, CV_8UC3);
	//
	int height = imageoutput.rows;
	int width = imageoutput.cols;
	int k_height = kernal.rows;
	int k_width = kernal.cols;
	double grayval0, grayval1, grayval2;
	//
	float* kernalelement = new float[k_height*k_width];
	double sum = 0;
	for (int r = 0; r < kernal.rows; r++) {
		for (int c = 0; c < kernal.cols; c++) {
			kernalelement[r*kernal.cols + c] = (kernal.at<float>(r, c));
			sum += kernal.at<float>(r, c);
		}
	}
	double Prescalefactor = 32767.0 / sum;
	for (int i = 0; i < k_height*k_width; i++) {
		kernalelement[i] *= Prescalefactor;
	}
	//
	for (int r = 0; r < height; r++) {
		cv::Vec3b* imageoutputdata = imageoutput.ptr<cv::Vec3b>(r);
		//
		for (int c = 0; c < width; c++) {
			//
			grayval0 = 0;
			grayval1 = 0;
			grayval2 = 0;
			for (int k_r = 0; k_r < k_height; k_r++) {
				for (int k_c = 0; k_c < k_width; k_c++) {
					grayval0 += kernalelement[k_r*k_width + k_c] * imageinput.at<cv::Vec3b>(r + k_r, c + k_c)[0];
					grayval1 += kernalelement[k_r*k_width + k_c] * imageinput.at<cv::Vec3b>(r + k_r, c + k_c)[1];
					grayval2 += kernalelement[k_r*k_width + k_c] * imageinput.at<cv::Vec3b>(r + k_r, c + k_c)[2];
				}
			}
			//
			imageoutputdata[c][0] = grayval0 / 32767;
			imageoutputdata[c][1] = grayval1 / 32767;
			imageoutputdata[c][2] = grayval2 / 32767;
		}
	}
	//
	delete[] kernalelement;
	return true;
}



bool IPOneImageConvolveNxM::RunIPOneImageConvolveNxM(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL || imageinput.rows < this->KernelHeight_ConvolveNxM || imageinput.cols < this->KernelWidth_ConvolveNxM) {
		return false;
	}
	//
	if (this->BoundaryMode_ConvolveNxM == 1) {
		//////【实现1】clipped
		int pixelsnum = this->KernelHeight_ConvolveNxM*this->KernelWidth_ConvolveNxM;
		for (int i = 0; i < pixelsnum; i++) {
			this->kernal_ConvolveNxM.at<float>(i / this->KernelWidth_ConvolveNxM, i % this->KernelWidth_ConvolveNxM) /= pixelsnum;
		}
		cv::filter2D(imageinput, imageresult, imageinput.depth(), this->kernal_ConvolveNxM, cv::Point(-1, -1), cv::BORDER_CONSTANT);
		imageresult = imageresult(cv::Rect(this->KernelWidth_ConvolveNxM % 2, this->KernelHeight_ConvolveNxM % 2, imageinput.cols - this->KernelWidth_ConvolveNxM + 1, imageinput.rows - this->KernelHeight_ConvolveNxM + 1)).clone();
		
		//////【实现2】
		//if (this->InputDepth_ConvolveNxM==0) {
		//	//8grey
		//	filterNxM_8grey_Clipped(imageinput, imageresult, this->kernal_ConvolveNxM);
		//}else if (this->InputDepth_ConvolveNxM == 1) {
		//	//16grey
		//	filterNxM_16grey_Clipped(imageinput, imageresult, this->kernal_ConvolveNxM);
		//}
		//else {
		//	//24color
		//	filterNxM_24color_Clipped(imageinput, imageresult, this->kernal_ConvolveNxM);
		//}
		
	}
	else {
		////////【实现1】Reflected
		int pixelsnum = this->KernelHeight_ConvolveNxM*this->KernelWidth_ConvolveNxM;
		for (int i = 0; i < pixelsnum; i++) {
			this->kernal_ConvolveNxM.at<float>(i / this->KernelWidth_ConvolveNxM, i % this->KernelWidth_ConvolveNxM) /= pixelsnum;
		}
		cv::filter2D(imageinput, imageresult, imageinput.depth(), this->kernal_ConvolveNxM, cv::Point(-1, -1), cv::BORDER_CONSTANT);


		//////【实现2】
		//if (this->InputDepth_ConvolveNxM == 0) {
		//	//8grey
		//	filterNxM_8grey_Clipped(imageinput, imageresult, this->kernal_ConvolveNxM);
		//	cv::copyMakeBorder(imageresult, imageresult, this->kernal_ConvolveNxM.rows/2, this->kernal_ConvolveNxM.rows / 2,
		//		this->kernal_ConvolveNxM.cols / 2, this->kernal_ConvolveNxM.cols / 2, cv::BORDER_REFLECT);
		//}
		//else if (this->InputDepth_ConvolveNxM == 1) {
		//	//16grey
		//	filterNxM_16grey_Clipped(imageinput, imageresult, this->kernal_ConvolveNxM);
		//	cv::copyMakeBorder(imageresult, imageresult, this->kernal_ConvolveNxM.rows / 2, this->kernal_ConvolveNxM.rows / 2,
		//		this->kernal_ConvolveNxM.cols / 2, this->kernal_ConvolveNxM.cols / 2, cv::BORDER_REFLECT);
		//}
		//else {
		//	//24color
		//	filterNxM_24color_Clipped(imageinput, imageresult, this->kernal_ConvolveNxM);
		//	cv::copyMakeBorder(imageresult, imageresult, this->kernal_ConvolveNxM.rows / 2, this->kernal_ConvolveNxM.rows / 2,
		//		this->kernal_ConvolveNxM.cols / 2, this->kernal_ConvolveNxM.cols / 2, cv::BORDER_REFLECT);
		//}
	}
	return true;
}


//【4】灰度均衡化
bool IPOneImageEqualize::RunIPOneImageEqualize(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}
	cv::equalizeHist(imageinput, imageresult);
	return true;
}



//【5】Expand
void IPOneImageExpand::SetParametersExpand(ParametersExpand params) {
	this->ExpansionX_Expand = params.ExpansionX;
	this->ExpansionY_Expand = params.ExpansionY;
	this->InputDepth_Expand = params.InputDepth;
	return;
}

bool IPOneImageExpand::RunIPOneImageExpand(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}
	cv::resize(imageinput, imageresult, cv::Size(imageinput.cols*this->ExpansionX_Expand, imageinput.rows*this->ExpansionY_Expand), 0, 0, cv::INTER_NEAREST);
	return true;
}


bool IPOneImageExpand::RunIPOneImageExpand_16range(cv::Mat& imageinput, cv::Mat& imageinputmask, cv::Mat& imageresult, cv::Mat& imageresultmask) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL ||
		imageinputmask.rows == 0 || imageinputmask.cols == 0 || imageinputmask.data == NULL || 
		imageinputmask.rows != imageinput.rows || imageinputmask.cols != imageinput.cols) {
		return false;
	}
	//
	cv::resize(imageinput, imageresult, cv::Size(imageinput.cols*this->ExpansionX_Expand, imageinput.rows*this->ExpansionY_Expand), 0, 0, cv::INTER_NEAREST);
	cv::resize(imageinputmask, imageresultmask, cv::Size(imageinput.cols*this->ExpansionX_Expand, imageinput.rows*this->ExpansionY_Expand), 0, 0, cv::INTER_NEAREST);
	//
	int height = imageinputmask.rows;
	int width = imageinputmask.cols;
	for (int r = 0; r < height; r++) {
		uchar* data = imageresultmask.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			if (data[c] > 0) {
				data[c] = 255;
			}
		}
	}
	//
	return true;
}




//【6】FlipRotate
void IPOneImageFlipRotate::SetParametersFlipRotate(ParametersFlipRotate params) {
	this->OperationInPixelSpace_FlipRotate = params.OperationInPixelSpace;  //0:不操作 1：旋转90 2：旋转180 3：旋转270 4：水平翻转 5：翻转并旋转90 6：翻转并旋转180 7：翻转并旋转270
	this->InputDepth_FlipRotate = params.InputDepth;
	return;
}


bool IPOneImageFlipRotate::RunIPOneImageFlipRotate(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}
	//
	if (this->OperationInPixelSpace_FlipRotate == 0) {
		//0:不操作
		imageresult = imageinput.clone();
	}
	else if (this->OperationInPixelSpace_FlipRotate == 1) {
		//1:旋转90
		cv::rotate(imageinput, imageresult, cv::ROTATE_90_CLOCKWISE);
	}
	else if (this->OperationInPixelSpace_FlipRotate == 2) {
		//2：旋转180
		cv::rotate(imageinput, imageresult, cv::ROTATE_180);
	}
	else if (this->OperationInPixelSpace_FlipRotate == 3) {
		//3：旋转270
		cv::rotate(imageinput, imageresult, cv::ROTATE_90_COUNTERCLOCKWISE);
	}
	else if (this->OperationInPixelSpace_FlipRotate == 4) {
		//4:水平翻转
		cv::flip(imageinput, imageresult, 1);
	}
	else if (this->OperationInPixelSpace_FlipRotate == 5) {
		//5：水平翻转并旋转90
		cv::flip(imageinput, imageresult, 1);
		cv::rotate(imageresult, imageresult, cv::ROTATE_90_CLOCKWISE);
	}
	else if (this->OperationInPixelSpace_FlipRotate == 6) {
		//6：水平翻转并旋转180 
		cv::flip(imageinput, imageresult, 1);
		cv::rotate(imageresult, imageresult, cv::ROTATE_180);
	}
	else {
		//7：水平翻转并旋转270
		cv::flip(imageinput, imageresult, 1);
		cv::rotate(imageresult, imageresult, cv::ROTATE_90_COUNTERCLOCKWISE);
	}
	return true;
}



//【7】高斯采样器(高斯滤波、二次采样、移位)
void GetKernalFromSmooth_Gauss(int Smooth, cv::Mat& Kernal) {
	int KernalSize = Smooth * 3 + 1;
	double Sigma = sqrt(Smooth*(Smooth + 2)) / 2;
	Kernal = cv::getGaussianKernel(KernalSize, Sigma, CV_8U);
}

void GetKernalFromSmooth_Gauss(int Smooth, int& KernalSize, double& Sigma) {
	KernalSize = Smooth * 3 + 1;
	Sigma = sqrt(Smooth*(Smooth + 2)) / 2;
}

void IPOneImageGaussSampler::SetParametersGaussSampler(ParametersGaussSampler params) {
	this->SampleX_GaussSampler = params.SampleX;
	this->SampleY_GaussSampler = params.SampleY;
	this->SmoothnessX_GaussSampler = params.SmoothnessX;
	this->SmoothnessY_GaussSampler = params.SmoothnessY;
	this->MagnitudeShift_GaussSampler = params.MagnitudeShift;           //-7到7
	this->InputDepth_GaussSampler = params.InputDepth;
	return;
}


bool IPOneImageGaussSampler::RunIPOneImageGaussSampler(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}
	//高斯滤波
	int KernalSizeX, KernalSizeY;
	double SigmaX, SigmaY;
	GetKernalFromSmooth_Gauss(this->SmoothnessX_GaussSampler, KernalSizeX, SigmaX);
	GetKernalFromSmooth_Gauss(this->SmoothnessY_GaussSampler, KernalSizeY, SigmaY);
	cv::Mat filtered;
	//二次采样
	cv::GaussianBlur(imageinput, filtered, cv::Size(KernalSizeX / 2 * 2 + 1, KernalSizeY / 2 * 2 + 1), SigmaX, SigmaY);
	//cv::GaussianBlur(imageinput, filtered, cv::Size(this->SmoothnessX_GaussSampler, this->SmoothnessY_GaussSampler), SigmaX, SigmaY);
	cv::resize(filtered, filtered, cv::Size(ceil(1.0*imageinput.cols / this->SampleX_GaussSampler), ceil(1.0*imageinput.rows / this->SampleY_GaussSampler)), 0, 0, cv::INTER_LINEAR);
	//灰度移位
	if (imageinput.channels() == 1) {
		imageresult = cv::Mat(filtered.size(), filtered.type());
		//
		int height = filtered.rows;
		int width = filtered.cols;
		if (this->MagnitudeShift_GaussSampler >= 0) {
			for (int r = 0; r < height; r++) {
				uchar* data = filtered.ptr<uchar>(r);
				uchar* dataresult = imageresult.ptr<uchar>(r);
				for (int c = 0; c < width; c++) {
					if (this->SampleX_GaussSampler > 1 || this->SampleY_GaussSampler > 1) {
						dataresult[c] = (data[c] << this->MagnitudeShift_GaussSampler) % 256;
					}
					else {
						dataresult[c] = min(max((data[c] << this->MagnitudeShift_GaussSampler), 0), 255);
					}
				}
			}
		}
		else {
			for (int r = 0; r < height; r++) {
				uchar* data = filtered.ptr<uchar>(r);
				uchar* dataresult = imageresult.ptr<uchar>(r);
				for (int c = 0; c < width; c++) {
					if (this->SampleX_GaussSampler > 1 || this->SampleY_GaussSampler > 1) {
						dataresult[c] = (data[c] >> abs(this->MagnitudeShift_GaussSampler)) % 256;
					}
					else {
						dataresult[c] = min(max((data[c] >> abs(this->MagnitudeShift_GaussSampler)), 0), 255);
					}
				}
			}
		}
		
	}
	else if (imageinput.channels() == 3) {
		int height = imageinput.rows;
		int width = imageinput.cols;
		if (this->MagnitudeShift_GaussSampler >= 0) {
			//左移
			for (int r = 0; r < height; r++) {
				cv::Vec3b* imageinputdata = imageinput.ptr<cv::Vec3b>(r);
				cv::Vec3b* imageresultdata = imageresult.ptr<cv::Vec3b>(r);
				for (int c = 0; c < width; c++) {
					if (this->SampleX_GaussSampler > 1 || this->SampleY_GaussSampler > 1) {
						imageresultdata[c][0] = (imageinputdata[c][0] << this->MagnitudeShift_GaussSampler) % 256;
						imageresultdata[c][1] = (imageinputdata[c][1] << this->MagnitudeShift_GaussSampler) % 256;
						imageresultdata[c][2] = (imageinputdata[c][2] << this->MagnitudeShift_GaussSampler) % 256;
					}
					else {
						imageresultdata[c][0] = min(max(imageinputdata[c][0] << this->MagnitudeShift_GaussSampler, 0), 255);
						imageresultdata[c][1] = min(max(imageinputdata[c][1] << this->MagnitudeShift_GaussSampler, 0), 255);
						imageresultdata[c][2] = min(max(imageinputdata[c][2] << this->MagnitudeShift_GaussSampler, 0), 255);
					}
				}
			}
		}
		else {
			//右移
			for (int r = 0; r < height; r++) {
				cv::Vec3b* imageinputdata = imageinput.ptr<cv::Vec3b>(r);
				cv::Vec3b* imageresultdata = imageresult.ptr<cv::Vec3b>(r);
				for (int c = 0; c < width; c++) {
					if (this->SampleX_GaussSampler > 1 || this->SampleY_GaussSampler > 1) {
						imageresultdata[c][0] = (imageinputdata[c][0] >> abs(this->MagnitudeShift_GaussSampler)) % 256;
						imageresultdata[c][1] = (imageinputdata[c][1] >> abs(this->MagnitudeShift_GaussSampler)) % 256;
						imageresultdata[c][2] = (imageinputdata[c][2] >> abs(this->MagnitudeShift_GaussSampler)) % 256;
					}
					else {
						imageresultdata[c][0] = min(max(imageinputdata[c][0] >> abs(this->MagnitudeShift_GaussSampler), 0), 255);
						imageresultdata[c][1] = min(max(imageinputdata[c][1] >> abs(this->MagnitudeShift_GaussSampler), 0), 255);
						imageresultdata[c][2] = min(max(imageinputdata[c][2] >> abs(this->MagnitudeShift_GaussSampler), 0), 255);
					}
				}
			}
		}
	}


	return true;
}


//【8】灰度形态调整
void IPOneImageGreyMorphology::SetParametersGreyMorphology(ParametersGreyMorphology params) {
	this->structelement_GreyMorphology = vector<cv::Mat>(params.structmentnums);
	for (int i = 0; i < params.structmentnums; i++) {
		cv::Mat structelement(3, 3, CV_8UC1);
		for (int j = i * 9; j < i * 9 + 9; j++) {
			structelement.at<uchar>((j - (i * 9)) / 3, j % 3) = (params.structelementdata[j]);   //(params.structelementdata[j]!=0)
		}
		this->structelement_GreyMorphology[i] = structelement;
	}
	//
	this->MorphologyOperation_GreyMorphology = params.MorphologyOperation; //1:erode 2:dilate 3:open 4:close 5:dilateminuserode 6:closeminusoriginal 7:originalminusopen
	this->OriginX_GreyMorphology = params.OriginX;
	this->OriginY_GreyMorphology = params.OriginY;
	this->InputDepth_GreyMorphology = params.InputDepth;
	return;
}


bool IPOneImageGreyMorphology::RunIPOneImageGreyMorphology(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}
	//
	cv::Mat elementLarge(this->structelement_GreyMorphology.size() * 2 + 1, this->structelement_GreyMorphology.size() * 2 + 1, CV_8UC1, cv::Scalar(0));
	cv::Mat element = this->structelement_GreyMorphology[0];
	element.copyTo(elementLarge(cv::Rect(this->structelement_GreyMorphology.size() - 1, this->structelement_GreyMorphology.size() - 1, 3, 3)));
	//
	for (int k = 1; k < this->structelement_GreyMorphology.size(); k++) {
		dilate(elementLarge, elementLarge, this->structelement_GreyMorphology[k]);
	}
	//
	cv::Point anchor(this->OriginX_GreyMorphology, this->OriginY_GreyMorphology);
	if (this->MorphologyOperation_GreyMorphology == 1) {
		//erode
		erode(imageinput, imageresult, elementLarge, anchor);
	}
	else if (this->MorphologyOperation_GreyMorphology == 2) {
		//dilate
		dilate(imageinput, imageresult, elementLarge, anchor);
	}
	else if (this->MorphologyOperation_GreyMorphology == 3) {
		//open
		morphologyEx(imageinput, imageresult, cv::MORPH_OPEN, elementLarge, anchor);
	}
	else if (this->MorphologyOperation_GreyMorphology == 4) {
		//close
		morphologyEx(imageinput, imageresult, cv::MORPH_CLOSE, elementLarge, anchor);
	}
	else if (this->MorphologyOperation_GreyMorphology == 5) {
		//dilateminuserode
		cv::Mat dilate, erode;
		cv::dilate(imageinput, dilate, elementLarge, anchor);
		cv::erode(imageinput, erode, elementLarge, anchor);
		imageresult = dilate - erode;
	}
	else if (this->MorphologyOperation_GreyMorphology == 6) {
		//closeminusoriginal
		cv::Mat close;
		morphologyEx(imageinput, close, cv::MORPH_CLOSE, elementLarge, anchor);
		imageresult = close - imageinput;
	}
	else {
		//originalminusopen
		cv::Mat open;
		morphologyEx(imageinput, open, cv::MORPH_OPEN, elementLarge, anchor);
		imageresult = open - imageinput;
	}
	//
	imageresult = imageresult(cv::Rect(this->structelement_GreyMorphology.size() - 1, this->structelement_GreyMorphology.size() - 1, imageresult.cols - this->structelement_GreyMorphology.size() * 2, imageresult.rows - this->structelement_GreyMorphology.size() * 2)).clone();
	return true;
}


//【9】灰度形态调整n*m
void IPOneImageGreyMorphologyNxM::SetParametersGreyMorphologyNxM(ParametersGreyMorphologyNxM params) {
	this->MorphologyOperation_GreyMorphologyNxM = params.MorphologyOperation; //1:erode 2:dilate 3:open 4:close 5:dilateminuserode 6:closeminusoriginal 7:originalminusopen
	this->KernelHeight_GreyMorphologyNxM = params.KernelHeight;
	this->KernelWidth_GreyMorphologyNxM = params.KernelWidth;
	this->KernelEnabled_GreyMorphologyNxM = params.KernelEnabled;
	this->InputDepth_GreyMorphologyNxM = params.InputDepth;
	//
	this->structelement_GreyMorphologyNxM = vector<int>(this->KernelHeight_GreyMorphologyNxM*this->KernelWidth_GreyMorphologyNxM);
	this->structelementmask_GreyMorphologyNxM = vector<int>(this->KernelHeight_GreyMorphologyNxM*this->KernelWidth_GreyMorphologyNxM);
	for (int i = 0; i < this->KernelHeight_GreyMorphologyNxM*this->KernelWidth_GreyMorphologyNxM; i++) {
		this->structelement_GreyMorphologyNxM[i] = params.structelementdata[i];
		this->structelementmask_GreyMorphologyNxM[i] = 1;    //(params.structelementmaskdata[i]!=0)
	}

	return;
}


bool IPOneImageGreyMorphologyNxM::RunIPOneImageGreyMorphologyNxM(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}
	//
	cv::Mat element(this->KernelHeight_GreyMorphologyNxM, this->KernelWidth_GreyMorphologyNxM, CV_8UC1, cv::Scalar(0));
	if (this->KernelEnabled_GreyMorphologyNxM == 1) {
		for (int i = 0; i < this->structelementmask_GreyMorphologyNxM.size(); i++) {
			if (this->structelementmask_GreyMorphologyNxM[i] !=0 ) {
				element.at<uchar>(i / this->KernelWidth_GreyMorphologyNxM, i%this->KernelWidth_GreyMorphologyNxM) = this->structelement_GreyMorphologyNxM[i];
			}
		}
	}
	else {
		for (int i = 0; i < this->structelementmask_GreyMorphologyNxM.size(); i++) {
			element.at<uchar>(i / this->KernelWidth_GreyMorphologyNxM, i%this->KernelWidth_GreyMorphologyNxM) = this->structelement_GreyMorphologyNxM[i];
		}
	}
	//
	if (this->MorphologyOperation_GreyMorphologyNxM == 1) {
		//erode
		erode(imageinput, imageresult, element);
	}
	else if (this->MorphologyOperation_GreyMorphologyNxM == 2) {
		//dilate
		dilate(imageinput, imageresult, element);
	}
	else if (this->MorphologyOperation_GreyMorphologyNxM == 3) {
		//open
		morphologyEx(imageinput, imageresult, cv::MORPH_OPEN, element);
	}
	else if (this->MorphologyOperation_GreyMorphologyNxM == 4) {
		//close
		morphologyEx(imageinput, imageresult, cv::MORPH_CLOSE, element);
	}
	else if (this->MorphologyOperation_GreyMorphologyNxM == 5) {
		//dilateminuserode
		cv::Mat dilate, erode;
		cv::dilate(imageinput, dilate, element);
		cv::erode(imageinput, erode, element);
		imageresult = dilate - erode;
	}
	else if (this->MorphologyOperation_GreyMorphologyNxM == 6) {
		//closeminusoriginal
		cv::Mat close;
		morphologyEx(imageinput, close, cv::MORPH_CLOSE, element);
		imageresult = close - imageinput;
	}
	else {
		//originalminusopen
		cv::Mat open;
		morphologyEx(imageinput, open, cv::MORPH_OPEN, element);
		imageresult = open - imageinput;
	}
	return true;
}



//【10】高通处理器

int FindMedian(int H[], int n, int medianindex, int &mNum)
{
	int median = 0;   //初始化中值为0
	int sum_cout = 0;  //求和
	int median_flag = medianindex - 1;  //中值标志
	for (int i = 0; i < n; i++)
	{
		sum_cout += H[i];
		if (sum_cout > median_flag)
		{
			median = i;
			break;
		}
	}
	mNum = sum_cout;
	return median;
}

int FindMedianFast(int H[], int n, int medianindex, int& mNum, int lastMedian) {
	int median = lastMedian;  // 使用上一次的中值作为起点
	int sum_count = mNum;     // 使用上次的mNum值

	// 通过 mNum 判断新的中值在当前值的左右哪边
	if (sum_count >= medianindex) {
		// 如果累计值已经超过 medianindex，从当前中值左侧开始向左查找
		for (int i = lastMedian; i >= 0; --i) {
			sum_count -= H[i];
			if (sum_count < medianindex) {
				median = i;
				sum_count += H[i];
				break;
			}
		}
	}
	else {
		// 如果累计值还没有到达 medianindex，从当前中值右侧开始向右查找
		for (int i = lastMedian+1; i < n; ++i) {
			sum_count += H[i];
			if (sum_count >= medianindex) {
				median = i;
				break;
			}
		}
	}

	mNum = sum_count;  // 更新 mNum
	return median;      // 返回新的中值
}


bool QuickMedianFluter_8(cv::Mat& OriImage, cv::Mat& ResImage, int sizex, int sizey) {
	if (OriImage.channels() != 1) {
		return false;
	}

	ResImage = OriImage.clone();
	int height = OriImage.rows;
	int width = OriImage.cols;
	int stride = OriImage.step;
	int radius_x = sizex / 2;
	int radius_y = sizey / 2;
	int medianindex = sizex * sizey / 2 + 1;
	//
	uchar* OriImagedata = OriImage.data;
	//
omp_set_num_threads(3);
//
#pragma omp parallel for
	for (int i = radius_y; i < height - radius_y; i++) {
		int Histogram[256] = { 0 };
		int median = 0;
		int mNum = 0;
		uchar* ResImagedata = ResImage.ptr<uchar>(i);
		// 初始化直方图和中值
		for (int k = i - radius_y; k <= i + radius_y; k++) {
			for (int h = 0; h < sizex; h++) {
				Histogram[OriImage.at<uchar>(k, h)]++;
			}
		}
		//
		median = FindMedianFast(Histogram, 256, medianindex, mNum, 0);
		//median = FindMedian(Histogram, 256, medianindex, mNum);
		ResImagedata[radius_x] = median;
		// 滑动窗口更新
		for (int j = radius_x + 1; j < width - radius_x; j++) {
			for (int k = i - radius_y; k <= i + radius_y; k++) {
				// 移除左列
				int left = OriImagedata[k*stride + j - radius_x - 1];
				Histogram[left]--;
				if (left <= median) {
					mNum--;
				}

				// 添加右列
				int right = OriImagedata[k*stride + j + radius_x];
				Histogram[right]++;
				if (right <= median) {
					mNum++;
				}
			}

			// 快速更新中值
			median = FindMedianFast(Histogram, 256, medianindex, mNum, median);
			//median = FindMedian(Histogram, 256, medianindex, mNum);
			ResImagedata[j] = median;
		}
	}

	return true;
}


////测试版本：沿y轴滑窗
//bool QuickMedianFluter_8(cv::Mat& OriImage, cv::Mat& ResImage, int sizex, int sizey) {
//	if (OriImage.channels() != 1) {
//		return false;
//	}
//
//	ResImage = OriImage.clone();
//	int height = OriImage.rows;
//	int width = OriImage.cols;
//	int radius_x = sizex / 2;
//	int radius_y = sizey / 2;
//	int medianindex = sizex * sizey / 2 + 1;
//#pragma omp parallel for
//	for (int i = radius_x; i < width - radius_x; i++) {
//		int Histogram[256] = { 0 };
//		int median = 0;
//		int mNum = 0;
//		// 初始化直方图和中值
//		for (int k = i - radius_x; k <= i + radius_x; k++) {
//			for (int h = 0; h < sizey; h++) {
//				Histogram[OriImage.at<uchar>(h, k)]++;
//			}
//		}
//		//
//		median = FindMedianFast(Histogram, 256, medianindex, mNum, 0);
//		ResImage.at<uchar>(radius_y, i) = median;
//		// 滑动窗口更新
//		for (int j = radius_y + 1; j < height - radius_y; j++) {
//			//
//			uchar* datatop = OriImage.ptr<uchar>(j - radius_y - 1);
//			uchar* databottom = OriImage.ptr<uchar>(j + radius_y);
//			uchar* dataResImage = ResImage.ptr<uchar>(j);
//			//
//			for (int k = i - radius_x; k <= i + radius_x; k++) {
//				// 移除上行
//				int top = datatop[k];
//				Histogram[top]--;
//				if (top <= median) {
//					mNum--;
//				}
//				// 添加下行
//				int bottom = databottom[k];
//				Histogram[bottom]++;
//				if (bottom <= median) {
//					mNum++;
//				}
//			}
//
//			// 快速更新中值
//			median = FindMedianFast(Histogram, 256, medianindex, mNum, median);
//			dataResImage[i] = median;
//		}
//	}
//
//	return true;
//}




bool QuickMedianFluter_16(cv::Mat& OriImage, cv::Mat& ResImage, int sizex, int sizey) {
	if (OriImage.channels() != 1) {
		return false;
	}

	ResImage = OriImage.clone();
	int height = OriImage.rows;
	int width = OriImage.cols;
	int radius_x = sizex / 2;
	int radius_y = sizey / 2;
	int medianindex = sizex * sizey / 2 + 1;
omp_set_num_threads(3);
#pragma omp parallel for
	for (int i = radius_y; i < height - radius_y; i++) {
		int Histogram[65536] = { 0 };
		int median = 0;
		int mNum = 0;
		ushort* ResImagedata = ResImage.ptr<ushort>(i);
		// 初始化直方图和中值
		for (int k = i - radius_y; k <= i + radius_y; k++) {
			for (int h = 0; h < sizex; h++) {
				Histogram[OriImage.at<ushort>(k, h)]++;
			}
		}
		//
		median = FindMedianFast(Histogram, 65536, medianindex, mNum, 0);
		//median = FindMedian(Histogram, 65536, medianindex, mNum);
		ResImagedata[radius_x] = median;
		// 滑动窗口更新
		for (int j = radius_x + 1; j < width - radius_x; j++) {
			for (int k = i - radius_y; k <= i + radius_y; k++) {
				// 移除左列
				int left = OriImage.at<ushort>(k, j - radius_x - 1);
				Histogram[left]--;
				if (left <= median) {
					mNum--;
				}

				// 添加右列
				int right = OriImage.at<ushort>(k, j + radius_x);
				Histogram[right]++;
				if (right <= median) {
					mNum++;
				}
			}

			// 快速更新中值
			median = FindMedianFast(Histogram, 65536, medianindex, mNum, median);
			//median = FindMedian(Histogram, 65536, medianindex, mNum);
			ResImagedata[j] = median;
		}
	}

	return true;
}


bool QuickMedianFluter_24(cv::Mat& OriImage, cv::Mat& ResImage, int sizex, int sizey) {
	if (OriImage.channels()!=3) {
		return false;
	}
	//
	vector<cv::Mat>imagesinput;
	cv::split(OriImage, imagesinput);
	//
	vector<cv::Mat>imageoutputs;
	for (int i = 0; i < 3;i++) {
		cv::Mat temp;
		QuickMedianFluter_8(imagesinput[i], temp, sizex, sizey);
		imageoutputs.push_back(temp);
	}
	cv::merge(imageoutputs, ResImage);
	return true;
}




void IPOneImageHighPassFilter::SetParametersHighPassFilter(ParametersHighPassFilter params) {
	this->ProcessingMode_HighPassFilter = params.ProcessingMode;  //0:gauss 1:mean 2:median
	this->KernelHeight_HighPassFilter = params.KernelHeight;
	this->KernelWidth_HighPassFilter = params.KernelWidth;
	this->InputDepth_HighPassFilter = params.InputDepth;
	this->SigmaX_HighPassFilter = params.SigmaX;
	this->SigmaY_HighPassFilter = params.SigmaY;
	return;
}



bool IPOneImageHighPassFilter::RunIPOneImageHighPassFilter(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}
	//
	int height = imageinput.rows;
	int width = imageinput.cols;
	//
	cv::Mat filtered;
	if (this->ProcessingMode_HighPassFilter == 0) {
		//高斯
		if (this->KernelWidth_HighPassFilter < 1 || this->KernelHeight_HighPassFilter < 1) {
			return false;
		}
		if (this->KernelWidth_HighPassFilter % 2 == 0) {
			this->KernelWidth_HighPassFilter += 1;
		}
		if (this->KernelHeight_HighPassFilter % 2 == 0) {
			this->KernelHeight_HighPassFilter += 1;
		}
		cv::GaussianBlur(imageinput, filtered, cv::Size(this->KernelWidth_HighPassFilter, this->KernelHeight_HighPassFilter), this->SigmaX_HighPassFilter, this->SigmaY_HighPassFilter);
		//imageresult = imageinput - imageresult;
	}
	else if (this->ProcessingMode_HighPassFilter == 1) {
		//均值
		if (this->KernelWidth_HighPassFilter < 1 || this->KernelHeight_HighPassFilter < 1) {
			return false;
		}
		cv::blur(imageinput, filtered, cv::Size(this->KernelWidth_HighPassFilter, this->KernelHeight_HighPassFilter));
		//imageresult = imageinput - imageresult;
	}
	else {
		//中值
		if (this->KernelWidth_HighPassFilter < 1 || this->KernelHeight_HighPassFilter < 1) {
			return false;
		}
		if (this->InputDepth_HighPassFilter == 0) {
			//输入8grey
			QuickMedianFluter_8(imageinput, filtered, this->KernelWidth_HighPassFilter, this->KernelHeight_HighPassFilter);
		}
		else if (this->InputDepth_HighPassFilter == 1) {
			//输入16grey
			QuickMedianFluter_16(imageinput, filtered, this->KernelWidth_HighPassFilter, this->KernelHeight_HighPassFilter);
		}
		else {
			//输入24color
			QuickMedianFluter_24(imageinput, filtered, this->KernelWidth_HighPassFilter, this->KernelHeight_HighPassFilter);
		}
		//imageresult = imageinput - imageresult;
	}
	//
	if (this->InputDepth_HighPassFilter == 0) {
		imageresult = cv::Mat(imageinput.size(), imageinput.type());
		for (int r = 0; r < height;r++) {
			for (int c = 0; c < width; c++) {
				int temp = - filtered.at<uchar>(r, c) + imageinput.at<uchar>(r, c);
				//imageresult.at<uchar>(r, c) = min(abs(temp), 255);
				imageresult.at<uchar>(r, c) = temp+128;

			}
		}
	}
	else if (this->InputDepth_HighPassFilter == 1) {
		imageresult = cv::Mat(imageinput.size(), imageinput.type());
		for (int r = 0; r < height; r++) {
			for (int c = 0; c < width; c++) {
				int temp = -filtered.at<uchar>(r, c) + imageinput.at<uchar>(r, c);
				imageresult.at<ushort>(r, c) = temp + 65535/2;
			}
		}
	}
	else {
		imageresult = cv::Mat(imageinput.size(), imageinput.type());
		for (int r = 0; r < height; r++) {
			for (int c = 0; c < width; c++) {
				int temp = -filtered.at<cv::Vec3b>(r, c)[0] + imageinput.at<cv::Vec3b>(r, c)[0];
				imageresult.at<cv::Vec3b>(r, c)[0] = temp + 128;
				temp = -filtered.at<cv::Vec3b>(r, c)[1] + imageinput.at<cv::Vec3b>(r, c)[1];
				imageresult.at<cv::Vec3b>(r, c)[1] = temp + 128;
				temp = -filtered.at<cv::Vec3b>(r, c)[2] + imageinput.at<cv::Vec3b>(r, c)[2];
				imageresult.at<cv::Vec3b>(r, c)[2] = temp + 128;
			}
		}
	}
	return true;
}



//【11】中值3*3
void IPOneImageMedian3x3::SetParametersMedian3x3(ParametersMedian3x3 params) {
	this->InputDepth_Median3x3 = params.InputDepth;
	return;
}
bool IPOneImageMedian3x3::RunIPOneImageMedian3x3(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows <3 || imageinput.cols <3 || imageinput.data == NULL) {
		return false;
	}

	////【实现1】
	cv::medianBlur(imageinput, imageresult, 3);
	imageresult = imageresult(cv::Rect(1,1, imageinput.cols-2, imageinput.rows - 2)).clone();


	////【实现2】
	//int flag = 1;
	//if (this->InputDepth_Median3x3 == 0) {
	//	flag =  QuickMedianFluter_8(imageinput, imageresult, 3, 3);
	//}
	//else if (this->InputDepth_Median3x3 == 1) {
	//	flag = QuickMedianFluter_16(imageinput, imageresult, 3, 3);
	//}
	//else {
	//	flag = QuickMedianFluter_24(imageinput, imageresult, 3, 3);
	//}
	//if (flag==0) {
	//	return false;
	//}
	//else {
	//	imageresult = imageresult(cv::Rect(1, 1, imageinput.cols - 2, imageinput.rows - 2)).clone();
	//}



	return true;
}



//【12】中值n*m
int FindMedian_missingvalues(int H[], int n, int medianindex, int &mNum,vector<int> missingvalues)
{
	int median = 0;   //初始化中值为0
	int sum_cout = 0;  //求和
	int median_flag = medianindex - 1;  //中值标志
	for (int i = 0; i < n; i++)
	{
		sum_cout += (H[i]-count(missingvalues.begin(), missingvalues.end(),i));
		if (sum_cout > median_flag)
		{
			median = i;
			break;
		}
	}
	mNum = sum_cout;
	return median;
}


bool QuickMedianFluter_8_mask(cv::Mat& OriImage, cv::Mat& ResImage, cv::Mat& kernal)
{
	if (OriImage.channels() != 1) {
		return false;
	}
	//
	int sizex = kernal.cols;
	int sizey = kernal.rows;
	//
	ResImage = OriImage.clone();
	//
	int height = OriImage.rows;   //height是行，对应下面的x
	int width = OriImage.cols;   //width是列，对应下面的n
	int radius_x = sizex / 2;    //半径
	int radius_y = sizey / 2;    //半径
	//
	int temp = 0;
	vector<cv::Point> mask0;
	for (int r = 0; r < kernal.rows; r++) {
		for (int c = 0; c < kernal.cols; c++) {
			if (kernal.at<uchar>(r, c) != 0) {
				temp++;
			}
			else {
				mask0.push_back(cv::Point(r, c));
			}
		}
	}
	int MissingValuesNum = mask0.size();
	//
	int medianindex = temp / 2 + 1;
	if (medianindex == 0) {
		return false;
	}
	//
omp_set_num_threads(3);
#pragma omp parallel for
	//处理边界，边界没法进行中值滤波，因此将边界所有像素赋值给ResImage
	for (int i = radius_y; i < height - radius_y; i++)  //height是行，对应x从上至下
	{
		int Histogram[256] = { 0 };
		int *MissingValues = new int[MissingValuesNum];
		//
		int median = 0;     //保存直方图中的中值对应的像素
		int mNum = 0;       //保存小于中值像素median的总个数
		int left = 0;       //最左列将要移除的
		int right = 0;      //最右边将要加入的
		//
		for (int k = i - radius_y; k <= i + radius_y; k++) {
			for (int h = 0; h < sizex; h++) {
				Histogram[OriImage.at<uchar>(k, h)]++;
			}
		}
		//去除不在mask内的元素
		for (int m = 0; m < MissingValuesNum; m++) {
			MissingValues[m] = (OriImage.at<uchar>(cv::Point(0, i - radius_y) + mask0[m]));
			Histogram[MissingValues[m]]--;
		}
		//
		//median = FindMedian(Histogram, 256, medianindex, mNum);
		median = FindMedianFast(Histogram, 256, medianindex, mNum,0);
		//
		for (int m = 0; m < MissingValuesNum; m++) {
			Histogram[MissingValues[m]]++;
		}
		//
		ResImage.at<uchar>(i, radius_x) = median;
		//
		for (int j = radius_x; j < width - radius_x; j++)   //width是列，对应y从左至右
		{
			//j在radius处，直方图已求，跳过
			if (j == radius_x) {
				continue;
			}
			//
			for (int k = i - radius_y; k <= i + radius_y; k++){
				//
				left = OriImage.at<uchar>(k, j - 1 - radius_x);
				Histogram[left]--;
				if (left <= median) {
					mNum--;
				}
				//
				right = OriImage.at<uchar>(k, j + radius_x);
				Histogram[right]++;
				if (right <= median) {
					mNum++;
				}
			}
			//去除不在mask内的元素
			for (int m = 0; m < MissingValuesNum; m++) {
				MissingValues[m] = (OriImage.at<uchar>(cv::Point(j - radius_x, i - radius_y) + mask0[m]));
				Histogram[MissingValues[m]]--;
				if (MissingValues[m] <= median) {
					mNum--;
				}
			}
			//
			//median = FindMedian(Histogram, 256, medianindex, mNum);
			median = FindMedianFast(Histogram, 256, medianindex, mNum, median);

			//
			for (int m = 0; m < MissingValuesNum; m++) {
				Histogram[MissingValues[m]]++;
				if (MissingValues[m] <= median) {
					mNum++;
				}
			}
			//
			ResImage.at<uchar>(i, j) = median;
		}
		//
		delete[] MissingValues;
	}
}



//bool QuickMedianFluter_8_mask(cv::Mat& OriImage, cv::Mat& ResImage, cv::Mat& kernal)
//{
//	if (OriImage.channels() != 1) {
//		return false;
//	}
//	//
//	int sizex = kernal.cols;
//	int sizey = kernal.rows;
//	//
//	ResImage = OriImage.clone();
//	//
//	int height = OriImage.rows;   //height是行，对应下面的x
//	int width = OriImage.cols;   //width是列，对应下面的n
//	int *Histogram = new int[256];
//	memset(Histogram, 0, 256 * sizeof(int));
//	int radius_x = sizex / 2;    //半径
//	int radius_y = sizey / 2;    //半径
//	//
//	int temp = 0;
//	vector<cv::Point> mask0;
//	for (int r = 0; r < kernal.rows; r++) {
//		for (int c = 0; c < kernal.cols; c++) {
//			if (kernal.at<uchar>(r, c) != 0) {
//				temp++;
//			}
//			else {
//				mask0.push_back(cv::Point(r,c));
//			}
//		}
//	}
//	int *MissingValues = new int[mask0.size()];
//	int MissingValuesNum = mask0.size();
//	//
//	int medianindex = temp / 2 + 1;
//	if (medianindex == 0) {
//		return false;
//	}
//	//
//	int median = 0;     //保存直方图中的中值对应的像素
//	int mNum = 0;       //保存小于中值像素median的总个数
//	int left = 0;       //最左列将要移除的
//	int right = 0;      //最右边将要加入的
//	//处理边界，边界没法进行中值滤波，因此将边界所有像素赋值给ResImage
//	for (int i = radius_y; i < height - radius_y; i++)  //height是行，对应x从上至下
//	{
//		//初始化Histogram
//		memset(Histogram, 0, 256 * sizeof(int));
//		for (int k = i - radius_y; k <= i + radius_y; k++){
//			for (int h = 0; h < sizex; h++){
//				Histogram[OriImage.at<uchar>(k, h)]++;
//			}
//		}
//
//		//不在mask内的元素
//		for (int m = 0; m < MissingValuesNum;m++) {
//			MissingValues[m] = (OriImage.at<uchar>(cv::Point(0, i - radius_y) + mask0[m]));
//		}
//		for (int m = 0;m< MissingValuesNum; m++) {
//			Histogram[MissingValues[m]]--;
//		}
//		//
//		//median = FindMedian_missingvalues(Histogram, 256, medianindex, mNum, missingvalues);
//		median = FindMedian(Histogram, 256, medianindex, mNum);
//		for (int m = 0; m < MissingValuesNum; m++) {
//			Histogram[MissingValues[m]]++;
//		}
//
//		ResImage.at<uchar>(i, radius_x) = median;
//
//
//		for (int j = radius_x; j < width - radius_x; j++)   //width是列，对应y从左至右
//		{
//			//j在radius处，直方图已求，跳过
//			if (j == radius_x) { 
//				continue; 
//			}
//			//根据算法，中心向右移动一位，将最左列的数移除直方图中
//			for (int k = i - radius_y; k <= i + radius_y; k++)
//			{
//				left = OriImage.at<uchar>(k, j - 1 - radius_x);
//				Histogram[left]--;
//			}
//
//			//根据算法，中心向右移动一位，将最右侧的数移入直方图中
//			for (int k = i - radius_y; k <= i + radius_y; k++)
//			{
//				right = OriImage.at<uchar>(k, j + radius_x);
//				Histogram[right]++;
//			}
//
//			//去除不在mask内的元素
//			for (int m = 0; m < MissingValuesNum; m++) {
//				MissingValues[m] = (OriImage.at<uchar>(cv::Point(j - radius_x, i - radius_y) + mask0[m]));
//			}
//			for (int m = 0; m < MissingValuesNum; m++) {
//				Histogram[MissingValues[m]]--;
//			}
//
//			//median = FindMedian_missingvalues(Histogram, 256, medianindex, mNum, missingvalues);
//			median = FindMedian(Histogram, 256, medianindex, mNum);
//			//
//			for (int m = 0; m < MissingValuesNum; m++) {
//				Histogram[MissingValues[m]]++;
//			}
//			//
//			ResImage.at<uchar>(i, j) = median;
//
//		}
//	}
//
//	delete[] Histogram;
//}

//bool QuickMedianFluter_8_mask(Mat& OriImage, Mat& ResImage, Mat& kernal) {
//	if (OriImage.channels() != 1) {
//		return false;
//	}
//	//
//	ResImage = OriImage.clone();
//	//
//	int sizex = kernal.cols;
//	int sizey = kernal.rows;
//	//
//	int height = OriImage.rows;   //height是行，对应下面的x
//	int width = OriImage.cols;   //width是列，对应下面的n
//	int radius_x = sizex / 2;    //半径
//	int radius_y = sizey / 2;    //半径
//	//
//	int temp = 0;
//	for (int r = 0; r < kernal.rows; r++) {
//		for (int c = 0; c < kernal.cols; c++) {
//			if (kernal.at<uchar>(r, c) != 0) {
//				temp++;
//			}
//		}
//	}
//	int medianindex = temp / 2 + 1;
//	if (medianindex == 0) {
//		return false;
//	}
//	//
//	for (int i = radius_y; i < height - radius_y; i++)  //height是行，对应x从上至下
//	{
//		for (int j = radius_x; j < width - radius_x; j++)   //width是列，对应y从左至右
//		{
//			//
//			vector<int> grayvals;
//			for (int k1 = i - radius_y; k1 <= i + radius_y; k1++) {
//				for (int k2 = j - radius_x; k2 <= j + radius_x; k2++)
//				{
//					if (kernal.at<uchar>(k1 - (i - radius_y), k2 - (j - radius_x)) != 0) {
//						grayvals.push_back(OriImage.at<uchar>(k1, k2));
//					}
//				}
//			}
//			//
//			std::sort(grayvals.begin(), grayvals.end());
//			ResImage.at<uchar>(i, j) = grayvals[medianindex];
//		}
//	}
//	return true;
//}


bool QuickMedianFluter_16_mask(cv::Mat& OriImage, cv::Mat& ResImage, cv::Mat& kernal)
{
	if (OriImage.channels() != 1) {
		return false;
	}
	//
	int sizex = kernal.cols;
	int sizey = kernal.rows;
	//
	ResImage = OriImage.clone();
	//
	int height = OriImage.rows;   //height是行，对应下面的x
	int width = OriImage.cols;   //width是列，对应下面的n
	int radius_x = sizex / 2;    //半径
	int radius_y = sizey / 2;    //半径
	//
	int temp = 0;
	vector<cv::Point> mask0;
	for (int r = 0; r < kernal.rows; r++) {
		for (int c = 0; c < kernal.cols; c++) {
			if (kernal.at<uchar>(r, c) != 0) {
				temp++;
			}
			else {
				mask0.push_back(cv::Point(r, c));
			}
		}
	}
	int MissingValuesNum = mask0.size();
	//
	int medianindex = temp / 2 + 1;
	if (medianindex == 0) {
		return false;
	}
	//
omp_set_num_threads(3);
#pragma omp parallel for
	//处理边界，边界没法进行中值滤波，因此将边界所有像素赋值给ResImage
	for (int i = radius_y; i < height - radius_y; i++)  //height是行，对应x从上至下
	{
		int Histogram[65536] = { 0 };
		int *MissingValues = new int[MissingValuesNum];
		//
		int median = 0;     //保存直方图中的中值对应的像素
		int mNum = 0;       //保存小于中值像素median的总个数
		int left = 0;       //最左列将要移除的
		int right = 0;      //最右边将要加入的
		//
		for (int k = i - radius_y; k <= i + radius_y; k++) {
			for (int h = 0; h < sizex; h++) {
				Histogram[OriImage.at<ushort>(k, h)]++;
			}
		}
		//去除不在mask内的元素
		for (int m = 0; m < MissingValuesNum; m++) {
			MissingValues[m] = (OriImage.at<ushort>(cv::Point(0, i - radius_y) + mask0[m]));
			Histogram[MissingValues[m]]--;
		}
		//
		//median = FindMedian(Histogram, 65536, medianindex, mNum);
		median = FindMedianFast(Histogram, 65536, medianindex, mNum, 0);
		//
		for (int m = 0; m < MissingValuesNum; m++) {
			Histogram[MissingValues[m]]++;
		}
		//
		ResImage.at<ushort>(i, radius_x) = median;
		//
		for (int j = radius_x; j < width - radius_x; j++)   //width是列，对应y从左至右
		{
			//j在radius处，直方图已求，跳过
			if (j == radius_x) {
				continue;
			}
			//
			for (int k = i - radius_y; k <= i + radius_y; k++) {
				//
				left = OriImage.at<ushort>(k, j - 1 - radius_x);
				Histogram[left]--;
				if (left <= median) {
					mNum--;
				}
				//
				right = OriImage.at<ushort>(k, j + radius_x);
				Histogram[right]++;
				if (right <= median) {
					mNum++;
				}
			}
			//去除不在mask内的元素
			for (int m = 0; m < MissingValuesNum; m++) {
				MissingValues[m] = (OriImage.at<ushort>(cv::Point(j - radius_x, i - radius_y) + mask0[m]));
				Histogram[MissingValues[m]]--;
				if (MissingValues[m] <= median) {
					mNum--;
				}
			}
			//
			//median = FindMedian(Histogram, 65536, medianindex, mNum);
			median = FindMedianFast(Histogram, 65536, medianindex, mNum, median);

			//
			for (int m = 0; m < MissingValuesNum; m++) {
				Histogram[MissingValues[m]]++;
				if (MissingValues[m] <= median) {
					mNum++;
				}
			}
			//
			ResImage.at<ushort>(i, j) = median;
		}
		//
		delete[] MissingValues;
	}
}




//bool QuickMedianFluter_16_mask(cv::Mat& OriImage, cv::Mat& ResImage, cv::Mat& kernal)
//{
//	if (OriImage.channels() != 1) {
//		return false;
//	}
//	//
//	int sizex = kernal.cols;
//	int sizey = kernal.rows;
//	//
//	ResImage = OriImage.clone();
//	//
//	int height = OriImage.rows;   //height是行，对应下面的x
//	int width = OriImage.cols;   //width是列，对应下面的n
//	int *Histogram = new int[65536];
//	memset(Histogram, 0, 65536 * sizeof(int));
//	int radius_x = sizex / 2;    //半径
//	int radius_y = sizey / 2;    //半径
//	//
//	int temp = 0;
//	vector<cv::Point> mask0;
//	for (int r = 0; r < kernal.rows; r++) {
//		for (int c = 0; c < kernal.cols; c++) {
//			if (kernal.at<uchar>(r, c) != 0) {
//				temp++;
//			}
//			else {
//				mask0.push_back(cv::Point(r, c));
//			}
//		}
//	}
//	int *MissingValues = new int[mask0.size()];
//	int MissingValuesNum = mask0.size();
//	//
//	int medianindex = temp / 2 + 1;
//	if (medianindex == 0) {
//		return false;
//	}
//	//
//	int median = 0;     //保存直方图中的中值对应的像素
//	int mNum = 0;       //保存小于中值像素median的总个数
//	int left = 0;       //最左列将要移除的
//	int right = 0;      //最右边将要加入的
//	//处理边界，边界没法进行中值滤波，因此将边界所有像素赋值给ResImage
//	for (int i = radius_y; i < height - radius_y; i++)  //height是行，对应x从上至下
//	{
//		//初始化Histogram
//		memset(Histogram, 0, 65536 * sizeof(int));
//		for (int k = i - radius_y; k <= i + radius_y; k++) {
//			for (int h = 0; h < sizex; h++) {
//				Histogram[OriImage.at<ushort>(k, h)]++;
//			}
//		}
//
//		//不在mask内的元素
//		for (int m = 0; m < MissingValuesNum; m++) {
//			MissingValues[m] = (OriImage.at<ushort>(cv::Point(0, i - radius_y) + mask0[m]));
//		}
//		for (int m = 0; m < MissingValuesNum; m++) {
//			Histogram[MissingValues[m]]--;
//		}
//		//
//		//median = FindMedian_missingvalues(Histogram, 256, medianindex, mNum, missingvalues);
//		median = FindMedian(Histogram, 65536, medianindex, mNum);
//		for (int m = 0; m < MissingValuesNum; m++) {
//			Histogram[MissingValues[m]]++;
//		}
//
//		ResImage.at<ushort>(i, radius_x) = median;
//
//
//		for (int j = radius_x; j < width - radius_x; j++)   //width是列，对应y从左至右
//		{
//			//j在radius处，直方图已求，跳过
//			if (j == radius_x) {
//				continue;
//			}
//			//根据算法，中心向右移动一位，将最左列的数移除直方图中
//			for (int k = i - radius_y; k <= i + radius_y; k++)
//			{
//				left = OriImage.at<ushort>(k, j - 1 - radius_x);
//				Histogram[left]--;
//			}
//
//			//根据算法，中心向右移动一位，将最右侧的数移入直方图中
//			for (int k = i - radius_y; k <= i + radius_y; k++)
//			{
//				right = OriImage.at<ushort>(k, j + radius_x);
//				Histogram[right]++;
//			}
//
//			//去除不在mask内的元素
//			for (int m = 0; m < MissingValuesNum; m++) {
//				MissingValues[m] = (OriImage.at<ushort>(cv::Point(j - radius_x, i - radius_y) + mask0[m]));
//			}
//			for (int m = 0; m < MissingValuesNum; m++) {
//				Histogram[MissingValues[m]]--;
//			}
//
//			//median = FindMedian_missingvalues(Histogram, 256, medianindex, mNum, missingvalues);
//			median = FindMedian(Histogram, 65536, medianindex, mNum);
//
//			for (int m = 0; m < MissingValuesNum; m++) {
//				Histogram[MissingValues[m]]++;
//			}
//
//			ResImage.at<ushort>(i, j) = median;
//
//		}
//	}
//
//	delete[] Histogram;
//	delete[] MissingValues;
//}
//


//bool QuickMedianFluter_16_mask(Mat& OriImage, Mat& ResImage, Mat& kernal) {
//	if (OriImage.channels() != 1) {
//		return false;
//	}
//	//
//	ResImage = OriImage.clone();
//	//
//	int sizex = kernal.cols;
//	int sizey = kernal.rows;
//	//
//	int height = OriImage.rows;   //height是行，对应下面的x
//	int width = OriImage.cols;   //width是列，对应下面的n
//	int radius_x = sizex / 2;    //半径
//	int radius_y = sizey / 2;    //半径
//	//
//	int temp = 0;
//	for (int r = 0; r < kernal.rows; r++) {
//		for (int c = 0; c < kernal.cols; c++) {
//			if (kernal.at<uchar>(r, c) != 0) {
//				temp++;
//			}
//		}
//	}
//	int medianindex = temp / 2 + 1;
//	if (medianindex == 0) {
//		return false;
//	}
//	//
//	for (int i = radius_y; i < height - radius_y; i++)  //height是行，对应x从上至下
//	{
//		for (int j = radius_x; j < width - radius_x; j++)   //width是列，对应y从左至右
//		{
//			//
//			vector<int> grayvals;
//			for (int k1 = i - radius_y; k1 <= i + radius_y; k1++) {
//				for (int k2 = j - radius_x; k2 <= j + radius_x; k2++)
//				{
//					if (kernal.at<uchar>(k1 - (i - radius_y), k2 - (j - radius_x)) != 0) {
//						grayvals.push_back(OriImage.at<ushort>(k1, k2));
//					}
//				}
//			}
//			//
//			std::sort(grayvals.begin(), grayvals.end());
//			ResImage.at<ushort>(i, j) = grayvals[medianindex];
//		}
//	}
//	return true;
//}


void IPOneImageMedianNxM::SetParametersMedianNxM(ParametersMedianNxM params) {
	this->KernelHeight_MedianNxM = params.KernelHeight;
	this->KernelWidth_MedianNxM = params.KernelWidth;
	this->InputDepth_MedianNxM = params.InputDepth;
	//
	this->kernal_MedianNxM = cv::Mat(this->KernelHeight_MedianNxM, this->KernelWidth_MedianNxM, CV_8UC1);
	//
	flagallone = 1;
	for (int i = 0; i < params.KernelHeight*params.KernelWidth; i++) {
		this->kernal_MedianNxM.at<uchar>(i / this->KernelWidth_MedianNxM, i%this->KernelWidth_MedianNxM) = params.kernaldata[i];
		if (params.kernaldata[i]==0) {
			flagallone = 0;
		}
	}
	return;
}


bool IPOneImageMedianNxM::RunIPOneImageMedianNxM(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL || this->kernal_MedianNxM.cols == 0) {
		return false;
	}
	//
	if (this->InputDepth_MedianNxM == 0) {
		//输入8grey
		if (flagallone==1) {
			//if (this->KernelWidth_MedianNxM== this->KernelHeight_MedianNxM) {
			//	cv::medianBlur(imageinput, imageresult, this->KernelWidth_MedianNxM);
			//}
			//else 
			{
				return QuickMedianFluter_8(imageinput, imageresult, this->KernelWidth_MedianNxM, this->KernelHeight_MedianNxM);
			}
		}
		else {
			return QuickMedianFluter_8_mask(imageinput, imageresult, this->kernal_MedianNxM);
		}
	}
	else {
		//输入16grey
		if (flagallone == 1) {
			//if (this->KernelWidth_MedianNxM == this->KernelHeight_MedianNxM) {
			//	cv::medianBlur(imageinput, imageresult, this->KernelWidth_MedianNxM);
			//}
			//else 
			{
				return QuickMedianFluter_16(imageinput, imageresult, this->KernelWidth_MedianNxM, this->KernelHeight_MedianNxM);
			}
		}
		else {
			return QuickMedianFluter_16_mask(imageinput, imageresult, this->kernal_MedianNxM);
		}
	}
	return true;

}


//【13】乘常数
IPOneImageMultiplyConstant::IPOneImageMultiplyConstant() {
	IfAVXsurpport = supportsAVX();
}


void IPOneImageMultiplyConstant::SetParametersMultiplyConstant(ParametersMultiplyConstant params) {
	this->ConstantValue_MultiplyConstant = params.ConstantValue;
	this->ConstantPlane0Value_MultiplyConstant = params.ConstantPlane0Value;
	this->ConstantPlane1Value_MultiplyConstant = params.ConstantPlane1Value;
	this->ConstantPlane2Value_MultiplyConstant = params.ConstantPlane2Value;
	this->OverflowMode_MultiplyConstant = params.OverflowMode;//0:截断 1：溢出
	this->OutputDepth_MultiplyConstant = params.OutputDepth;
	this->InputDepth_MultiplyConstant = params.InputDepth;
	return;
}

bool IPOneImageMultiplyConstant::RunIPOneImageMultiplyConstant(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (this->IfAVXsurpport) {
		return this->RunIPOneImageMultiplyConstant_AVX(imageinput, imageresult);
	}
	else {

		return this->RunIPOneImageMultiplyConstant_SSE(imageinput, imageresult);
	}
}




bool IPOneImageMultiplyConstant::RunIPOneImageMultiplyConstant_SSE(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}
	//
	if (imageinput.channels() == 1) {
		if (this->InputDepth_MultiplyConstant == 0 && this->OutputDepth_MultiplyConstant == 0) {
			//输入8grey,输出8grey
			imageresult = cv::Mat(imageinput.size(), CV_8UC1);
			int height = imageinput.rows;
			int width = imageinput.cols;

			////【实现1】
			//for (int r = 0; r < height; r++) {
			//	uchar* imageinput_data = imageinput.ptr<uchar>(r);
			//	uchar* imageresult_data = imageresult.ptr<uchar>(r);
			//	for (int c = 0; c < width; c++) {
			//		float temp = (imageinput_data[c] * this->ConstantValue_MultiplyConstant);
			//		int inttemp = floor(temp);
			//		if (temp - inttemp > 0.4449) {
			//			inttemp++;
			//		}
			//		//
			//		if (this->OverflowMode_MultiplyConstant == 0) {
			//			imageresult_data[c] = min(max(inttemp, 0), 255);
			//		}
			//		else {
			//			imageresult_data[c] = inttemp %256;
			//		}
			//	}
			//}



			//【实现2】
			__m128 Constant = _mm_set1_ps(this->ConstantValue_MultiplyConstant);
			//
			for (int r = 0; r < height; r++) {
				uchar* imageinput_data = imageinput.ptr<uchar>(r);
				uchar* imageresult_data = imageresult.ptr<uchar>(r);
				int c;
				for (c = 0; c < width - 15; c += 4) {
					//读入数据和相乘
					__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data + c));
					__m128i p1aL_input_4i = _mm_shuffle_epi8(p1aL_input, move1_8);
					__m128 p1aL_input_4f = _mm_cvtepi32_ps(p1aL_input_4i);
					__m128 multiresult_4f = _mm_mul_ps(p1aL_input_4f, Constant);
					//对结果进行四舍五入
					__m128 multiresult_4f_floor = _mm_floor_ps(multiresult_4f);
					__m128 multiresult_4f_addtemp = _mm_mul_ps(_mm_and_ps(_mm_cmple_ps(_mm_sub_ps(multiresult_4f, multiresult_4f_floor), halfones), highBitsMask), fuones);
					__m128 multiresult_4f_round = _mm_add_ps(_mm_add_ps(multiresult_4f_floor, multiresult_4f_addtemp), ones);
					//__m128 multiresult_4f_round = _mm_round_ps(multiresult_4f, _MM_FROUND_TO_NEAREST_INT);
					//
					__m128i multiresult_4i = _mm_cvtps_epi32(multiresult_4f_round);
					//
					if (this->OverflowMode_MultiplyConstant == 0) {
						__m128i result = _mm_shuffle_epi8(_mm_min_epi32(highs, _mm_max_epi32(lows, multiresult_4i)), move2_8);
						_mm_storeu_si128((__m128i *)(imageresult_data + c), result);
					}
					else {
						__m128i result = _mm_shuffle_epi8(_mm_sub_epi32(multiresult_4i, _mm_slli_epi32(_mm_srli_epi32(multiresult_4i, 8), 8)), move2_8);
						_mm_storeu_si128((__m128i *)(imageresult_data + c), result);
					}
				}
				for (; c < width; c++) {
					float temp = (imageinput_data[c] * this->ConstantValue_MultiplyConstant);
					int inttemp = floor(temp);
					if (temp - inttemp > 0.4449) {
						inttemp++;
					}
					//
					if (this->OverflowMode_MultiplyConstant == 0) {
						imageresult_data[c] = min(max(inttemp, 0), 255);
					}
					else {
						imageresult_data[c] = inttemp % 256;
					}
				}
			}
		}
		else if (this->InputDepth_MultiplyConstant == 0 && this->OutputDepth_MultiplyConstant == 1) {
			//输入8grey,输出16grey
			imageresult = cv::Mat(imageinput.size(), CV_16UC1);
			int height = imageinput.rows;
			int width = imageinput.cols;

			//【实现1】
			for (int r = 0; r < height; r++) {
				uchar* imageinput_data = imageinput.ptr<uchar>(r);
				ushort* imageresult_data = imageresult.ptr<ushort>(r);
				for (int c = 0; c < width; c++) {
					float temp = (imageinput_data[c] * this->ConstantValue_MultiplyConstant);
					int inttemp = floor(temp);
					if (temp - inttemp > 0.4449) {
						inttemp++;
					}
					//
					if (this->OverflowMode_MultiplyConstant == 0) {
						imageresult_data[c] = min(max(inttemp, 0), 65535);
					}
					else {
						imageresult_data[c] = inttemp % 65536;
					}
				}
			}
		}
		else if (this->InputDepth_MultiplyConstant == 1 && this->OutputDepth_MultiplyConstant == 0) {
			//输入16grey,输出8grey
			imageresult = cv::Mat(imageinput.size(), CV_8UC1);
			int height = imageinput.rows;
			int width = imageinput.cols;
			for (int r = 0; r < height; r++) {
				ushort* imageinput_data = imageinput.ptr<ushort>(r);
				uchar* imageresult_data = imageresult.ptr<uchar>(r);
				for (int c = 0; c < width; c++) {
					float temp = (imageinput_data[c] * this->ConstantValue_MultiplyConstant);
					int inttemp = floor(temp);
					if (temp - inttemp > 0.4449) {
						inttemp++;
					}
					if (this->OverflowMode_MultiplyConstant == 0) {
						imageresult_data[c] = min(max(inttemp, 0), 255);
					}
					else {
						imageresult_data[c] = inttemp % 256;
					}

				}
			}
		}
		else {
			//输入16grey,输出16grey
			imageresult = cv::Mat(imageinput.size(), CV_16UC1);
			int height = imageinput.rows;
			int width = imageinput.cols;


			//【实现1】
			for (int r = 0; r < height; r++) {
				ushort* imageinput_data = imageinput.ptr<ushort>(r);
				ushort* imageresult_data = imageresult.ptr<ushort>(r);
				for (int c = 0; c < width; c++) {
					float temp = (imageinput_data[c] * this->ConstantValue_MultiplyConstant);
					int inttemp = floor(temp);
					if (temp - inttemp > 0.4449) {
						inttemp++;
					}
					if (this->OverflowMode_MultiplyConstant == 0) {
						imageresult_data[c] = min(max(inttemp, 0), 65535);
					}
					else {
						imageresult_data[c] = inttemp % 65536;
					}
				}
			}

		}

	}
	else {
		//彩色图像
		imageresult = cv::Mat(imageinput.size(), imageinput.type());
		int height = imageinput.rows;
		int width = imageinput.cols;
		int stride = imageinput.step;
		int stride_result = imageresult.step;

		////【1】实现1
		//for (int r = 0; r < height; r++) {
		//	Vec3b* imageinput_data = imageinput.ptr<Vec3b>(r);
		//	Vec3b* imageresult_data = imageresult.ptr<Vec3b>(r);
		//	for (int c = 0; c < width; c++) {
		//		//
		//		float temp0 = (imageinput_data[c][0] * this->ConstantPlane0Value_MultiplyConstant);
		//		int inttemp0 = floor(temp0);
		//		if (temp0 - inttemp0 > 0.4449) {
		//			inttemp0++;
		//		}
		//		//
		//		float temp1 = (imageinput_data[c][1] * this->ConstantPlane1Value_MultiplyConstant);
		//		int inttemp1 = floor(temp1);
		//		if (temp1 - inttemp1 > 0.4449) {
		//			inttemp1++;
		//		}
		//		//
		//		float temp2 = (imageinput_data[c][2] * this->ConstantPlane2Value_MultiplyConstant);
		//		int inttemp2 = floor(temp2);
		//		if (temp2 - inttemp2 > 0.4449) {
		//			inttemp2++;
		//		}
		//		if (this->OverflowMode_MultiplyConstant == 0) {
		//			imageresult_data[c][0] = min(max(inttemp0, 0), 255);
		//			imageresult_data[c][1] = min(max(inttemp1, 0), 255);
		//			imageresult_data[c][2] = min(max(inttemp2, 0), 255);
		//		}
		//		else {
		//			imageresult_data[c][0] = inttemp0 % 256;
		//			imageresult_data[c][1] = inttemp1 % 256;
		//			imageresult_data[c][2] = inttemp2 % 256;
		//		}
		//	}
		//}



		////【2】实现2
		uchar *imageinputdata = imageinput.data;
		uchar *imageresultdata = imageresult.data;
		//
		__m128 Constant = _mm_set_ps(0,this->ConstantPlane0Value_MultiplyConstant, this->ConstantPlane1Value_MultiplyConstant, this->ConstantPlane2Value_MultiplyConstant);
		__m128 halfones = _mm_set1_ps(0.4449);
		__m128 ones = _mm_set1_ps(1.0f);
		__m128 fuones = _mm_set1_ps(-1.0f);
		__m128 highBitsMask = _mm_set1_ps(1.0f);
		//
		__m128i lows = _mm_set1_epi32(0);
		__m128i highs = _mm_set1_epi32(255);
		//
		__m128i move1_24 = _mm_setr_epi8(0, -1, -1, -1, 1, -1, -1, -1, 2, -1, -1, -1, -1, -1, -1, -1);
		__m128i move2_24 = _mm_setr_epi8(0, 4, 8, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
		for (int r = 0; r < height; r++) {
			uchar* imageinput_data = imageinputdata + r * stride;
			uchar* imageresult_data = imageresultdata + r * stride_result;
			//
			int c = 0;
			for (; c < width-5; c++) {
				//读入数据和相乘
				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data + c*3));
				__m128i p1aL_input_3i = _mm_shuffle_epi8(p1aL_input, move1_24);
				__m128 p1aL_input_3f = _mm_cvtepi32_ps(p1aL_input_3i);
				__m128 multiresult_3f = _mm_mul_ps(p1aL_input_3f, Constant);
				//对结果进行四舍五入
				__m128 multiresult_3f_floor = _mm_floor_ps(multiresult_3f);
				__m128 multiresult_3f_addtemp = _mm_mul_ps(_mm_and_ps(_mm_cmple_ps(_mm_sub_ps(multiresult_3f, multiresult_3f_floor), halfones), highBitsMask), fuones);
				__m128 multiresult_3f_round = _mm_add_ps(_mm_add_ps(multiresult_3f_floor, multiresult_3f_addtemp), ones);
				//__m128 multiresult_4f_round = _mm_round_ps(multiresult_4f, _MM_FROUND_TO_NEAREST_INT);
				//
				__m128i multiresult_3i = _mm_cvtps_epi32(multiresult_3f_round);
				//
				if (this->OverflowMode_MultiplyConstant == 0) {
					__m128i result = _mm_shuffle_epi8(_mm_min_epi32(highs, _mm_max_epi32(lows, multiresult_3i)), move2_24);
					_mm_storeu_si128((__m128i *)(imageresult_data + c * 3), result);
				}
				else {
					__m128i result = _mm_shuffle_epi8(_mm_sub_epi32(multiresult_3i, _mm_slli_epi32(_mm_srli_epi32(multiresult_3i, 8), 8)), move2_24);
					_mm_storeu_si128((__m128i *)(imageresult_data + c * 3), result);
				}
			}
			
			for (; c < width; c++) {
				//
				float temp0 = (imageinput_data[c*3] * this->ConstantPlane2Value_MultiplyConstant);
				int inttemp0 = floor(temp0);
				if (temp0 - inttemp0 > 0.4449) {
					inttemp0++;
				}
				//
				float temp1 = (imageinput_data[c*3+1] * this->ConstantPlane1Value_MultiplyConstant);
				int inttemp1 = floor(temp1);
				if (temp1 - inttemp1 > 0.4449) {
					inttemp1++;
				}
				//
				float temp2 = (imageinput_data[c * 3 + 2] * this->ConstantPlane0Value_MultiplyConstant);
				int inttemp2 = floor(temp2);
				if (temp2 - inttemp2 > 0.4449) {
					inttemp2++;
				}
				if (this->OverflowMode_MultiplyConstant == 0) {
					imageresult_data[c * 3 + 0] = min(max(inttemp0, 0), 255);
					imageresult_data[c * 3 + 1] = min(max(inttemp1, 0), 255);
					imageresult_data[c * 3 + 2] = min(max(inttemp2, 0), 255);
				}
				else {
					imageresult_data[c * 3 + 0] = inttemp0 % 256;
					imageresult_data[c * 3 + 1] = inttemp1 % 256;
					imageresult_data[c * 3 + 2] = inttemp2 % 256;
				}
			}
		}

	}

	return true;
}





//【14】丢失像素(输入一张16grey和一张8greymask)
void IPOneImageMissingPixel::SetParametersMissingPixel(ParametersMissingPixel params) {
	this->ValueComputation_MissingPixel = params.ValueComputation;  //1.neighborminimum 2:neighbormaximun 3:neighborinterpolation 4:global
	this->Direction_MissingPixel = params.Direction;                //1:horizontal 2:vertical 3:both
	this->GlobalValueMode_MissingPixel = params.GlobalValueMode;    //1:fixed(使用FixedGlobalValue) 2:imageminimun 3:imagemaximun 4:imageaverage
	this->FixedGlobalValue_MissingPixel = params.FixedGlobalValue;
	this->InputDepth_MissingPixel = params.InputDepth;
	return;
}



bool IPOneImageMissingPixel::RunIPOneImageMissingPixel(cv::Mat imageinput, cv::Mat& imagemask, cv::Mat& imageresultoutput, cv::Mat& imagemaskoutput) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL || imageinput.size() != imagemask.size()) {
		return false;
	}
	int height = imageinput.rows;
	int width = imageinput.cols;
	//【1】计算全局默认值（最大、最小、均值、指定）
	//注意：当全局均无可用像素时，最大、最小、均值返回false
	int grayvalglobal = 0;
	{
		if (this->GlobalValueMode_MissingPixel == 1) {
			//默认值
			grayvalglobal = this->FixedGlobalValue_MissingPixel;
		}
		else if (this->GlobalValueMode_MissingPixel == 2) {
			//最小值
			grayvalglobal = 65536;
			for (int r = 0; r < height; r++) {
				ushort* imageinputdata = imageinput.ptr<ushort>(r);
				uchar* imagemaskdata = imagemask.ptr<uchar>(r);
				for (int c = 0; c < width; c++) {
					if (imagemaskdata[c] != 0) {
						if (imageinputdata[c] < grayvalglobal) {
							grayvalglobal = imageinputdata[c];
						}
					}
				}
			}
			if (grayvalglobal == 65536) {
				return false;
			}
		}
		else if (this->GlobalValueMode_MissingPixel == 3) {
			//最大值
			grayvalglobal = -1;
			for (int r = 0; r < height; r++) {
				ushort* imageinputdata = imageinput.ptr<ushort>(r);
				uchar* imagemaskdata = imagemask.ptr<uchar>(r);

				for (int c = 0; c < width; c++) {
					if (imagemaskdata[c] != 0) {
						if (imageinputdata[c] > grayvalglobal) {
							grayvalglobal = imageinputdata[c];
						}
					}
				}
			}
			if (grayvalglobal == -1) {
				return false;
			}
		}
		else {
			//平均值
			double grayval = 0;
			int pixelnum = 0;
			grayvalglobal = -1;
			for (int r = 0; r < height; r++) {
				ushort* imageinputdata = imageinput.ptr<ushort>(r);
				uchar* imagemaskdata = imagemask.ptr<uchar>(r);
				for (int c = 0; c < width; c++) {
					if (imagemaskdata[c] != 0) {
						grayval += imageinputdata[c];
						pixelnum++;
					}
				}
			}
			if (pixelnum == 0) {
				return false;
			}
			else {
				grayvalglobal = grayval / pixelnum;
			}
		}
	}
	//【2】获取imagemask在行方向和列方向的游程
	imageresultoutput = imageinput.clone();
	vector<vector<int>> missruns_row;     //行方向游程
	vector<vector<int>> missruns_col;     //列方向游程
	if (this->ValueComputation_MissingPixel != 4) {
		if (this->Direction_MissingPixel == 1 || this->Direction_MissingPixel == 3) {
			//需要计算行方向游程
			int flag = 0;
			bool masknowflag;
			int runstarttemp = 0;
			for (int r = 0; r < height; r++) {
				flag = 0;
				vector<int> missruns;
				uchar* imagemaskdata = imagemask.ptr<uchar>(r);
				//1.获取imagemask在本行的游程
				for (int c = 0; c < width; c++) {
					masknowflag = (imagemaskdata[c] == 0);
					if (flag == 0) {
						if (masknowflag == 0) {
							continue;
						}
						else {
							//开始一个新游程
							runstarttemp = c;
							flag = 1;
							//如果当前为尾列，保存当前游程
							if (c == width - 1) {
								missruns.push_back(runstarttemp);
								missruns.push_back(c);
								flag = 0;
								continue;
							}
							continue;
						}
					}
					else {
						if (masknowflag == 0) {
							//结束并保存一个游程
							missruns.push_back(runstarttemp);
							missruns.push_back(c - 1);
							flag = 0;
							continue;
						}
						if (c == width - 1) {
							//如果当前为尾列，保存当前游程
							missruns.push_back(runstarttemp);
							missruns.push_back(c);
							flag = 0;
							continue;
						}
					}
				}
				missruns_row.push_back(missruns);
			}
		}
		if (this->Direction_MissingPixel == 2 || this->Direction_MissingPixel == 3) {
			//需要计算列方向游程
			int flag = 0;
			bool masknowflag;
			int runstarttemp = 0;
			for (int c = 0; c < width; c++) {
				flag = 0;
				vector<int> missruns;
				for (int r = 0; r < height; r++) {
					masknowflag = (imagemask.at<uchar>(r, c) == 0);
					if (flag == 0) {
						if (masknowflag == 0) {
							continue;
						}
						else {
							//开始一个新的游程
							runstarttemp = r;
							flag = 1;
							//最后一行，保存当前游程
							if (r == height - 1) {
								missruns.push_back(runstarttemp);
								missruns.push_back(r);
								flag = 0;
								continue;
							}
							continue;
						}
					}
					else {
						if (masknowflag == 0) {
							//结束并保存一个游程
							missruns.push_back(runstarttemp);
							missruns.push_back(r - 1);
							flag = 0;
							continue;
						}
						if (r == height - 1) {
							//最后一行，保存当前游程
							missruns.push_back(runstarttemp);
							missruns.push_back(r);
							flag = 0;
							continue;
						}

					}
				}
				missruns_col.push_back(missruns);
			}
		}
	}
	//【3】开始进行丢失像素填充
	if (this->ValueComputation_MissingPixel == 1 || this->ValueComputation_MissingPixel == 2 || this->ValueComputation_MissingPixel == 3) {
		//[1]neighborminimum[2]neighbormaximun[3]both
		if (this->Direction_MissingPixel == 1) {
			//【1.水平horizontal】
			for (int r = 0; r < height; r++) {
				//1.获取imagemask在本行的游程
				vector<int> missruns_r = missruns_row[r];
				//2.丢失像素填充
				if (missruns_r.size() == 0) {
					//本行无丢失像素
					continue;
				}
				else if (missruns_r.size() == 2 && missruns_r[0] == 0 && missruns_r[1] == width - 1) {
					//本行像素全部丢失
					ushort* imageresultdata = imageresultoutput.ptr<ushort>(r);
					for (int c = 0; c < width; c++) {
						imageresultdata[c] = grayvalglobal;
					}
				}
				else {
					//本行像素部分丢失
					int grayval1, grayval2;
					ushort* imageinputdata = imageinput.ptr<ushort>(r);
					ushort* imageresultdata = imageresultoutput.ptr<ushort>(r);
					int grayval;
					if (this->ValueComputation_MissingPixel == 1) {
						//neighborminimun
						for (int j = 0; j < missruns_r.size(); j += 2) {
							if (missruns_r[j] == 0 || missruns_r[j + 1] == width - 1) {
								grayval = grayvalglobal;
							}
							else {
								grayval1 = imageinputdata[missruns_r[j] - 1];
								grayval2 = imageinputdata[missruns_r[j + 1] + 1];
								grayval = min(grayval1, grayval2);
							}
							//
							for (int c = missruns_r[j]; c <= missruns_r[j + 1]; c++) {
								imageresultdata[c] = grayval;
							}
						}
					}
					else if (this->ValueComputation_MissingPixel == 2) {
						//neighbormaximun
						for (int j = 0; j < missruns_r.size(); j += 2) {
							if (missruns_r[j] == 0 || missruns_r[j + 1] == width - 1) {
								grayval = grayvalglobal;
							}
							else {
								grayval1 = imageinputdata[missruns_r[j] - 1];
								grayval2 = imageinputdata[missruns_r[j + 1] + 1];
								grayval = max(grayval1, grayval2);
							}
							for (int c = missruns_r[j]; c <= missruns_r[j + 1]; c++) {
								imageresultdata[c] = grayval;
							}
						}
					}
					else {
						//NeighborInterpolation
						float grayvalstep;
						for (int j = 0; j < missruns_r.size(); j += 2) {
							if (missruns_r[j] == 0 || missruns_r[j + 1] == width - 1) {
								grayval = grayvalglobal;
								for (int c = missruns_r[j]; c <= missruns_r[j + 1]; c++) {
									imageresultdata[c] = grayval;
								}
							}
							else {
								grayval1 = imageinputdata[missruns_r[j] - 1];
								grayval2 = imageinputdata[missruns_r[j + 1] + 1];
								//grayval = floor((grayval1 + grayval2)/2);    //步长
								grayvalstep = 1.0*(grayval2 - grayval1) / (missruns_r[j + 1] - missruns_r[j] + 2);
								for (int c = missruns_r[j]; c <= missruns_r[j + 1]; c++) {
									imageresultdata[c] = grayval1 + grayvalstep * (c - missruns_r[j] + 1);
								}
							}
						}
					}
				}
			}
		}
		else if (this->Direction_MissingPixel == 2) {
			//【竖直vertical】
			for (int c = 0; c < width; c++) {
				//1.获取imagemask在本列的游程
				vector<int> missruns_c = missruns_col[c];
				//2.丢失像素填充
				if (missruns_c.size() == 0) {
					//本列无丢失像素
					continue;
				}
				else if (missruns_c.size() == 2 && missruns_c[0] == 0 && missruns_c[1] == height - 1) {
					//本列像素全部丢失
					for (int r = 0; r < height; r++) {
						imageresultoutput.at<ushort>(r, c) = grayvalglobal;
					}
				}
				else {
					//本列像素部分丢失
					int grayval1, grayval2;
					int grayval;
					if (this->ValueComputation_MissingPixel == 1) {
						//neighborminimun
						for (int j = 0; j < missruns_c.size(); j += 2) {
							if (missruns_c[j] == 0 || missruns_c[j + 1] == height - 1) {
								grayval = grayvalglobal;
							}
							else {
								grayval1 = imageinput.at<ushort>(missruns_c[j] - 1, c);
								grayval2 = imageinput.at<ushort>(missruns_c[j + 1] + 1, c);
								grayval = min(grayval1, grayval2);
							}
							for (int r = missruns_c[j]; r <= missruns_c[j + 1]; r++) {
								imageresultoutput.at<ushort>(r, c) = grayval;
							}
						}
					}
					else if (this->ValueComputation_MissingPixel == 2) {
						//neighbormaximun
						for (int j = 0; j < missruns_c.size(); j += 2) {
							if (missruns_c[j] == 0 || missruns_c[j + 1] == height - 1) {
								grayval = grayvalglobal;
							}
							else {
								grayval1 = imageinput.at<ushort>(missruns_c[j] - 1, c);
								grayval2 = imageinput.at<ushort>(missruns_c[j + 1] + 1, c);
								grayval = max(grayval1, grayval2);
							}
							for (int r = missruns_c[j]; r <= missruns_c[j + 1]; r++) {
								imageresultoutput.at<ushort>(r, c) = grayval;
							}
						}
					}
					else {
						//NeighborInterpolation
						float grayvalstep;
						for (int j = 0; j < missruns_c.size(); j += 2) {
							if (missruns_c[j] == 0 || missruns_c[j + 1] == height - 1) {
								grayval = grayvalglobal;
								for (int r = missruns_c[j]; r <= missruns_c[j + 1]; r++) {
									imageresultoutput.at<ushort>(r, c) = grayval;
								}
							}
							else {
								grayval1 = imageinput.at<ushort>(missruns_c[j] - 1, c);
								grayval2 = imageinput.at<ushort>(missruns_c[j + 1] + 1, c);
								//
								grayvalstep = 1.0*(grayval2 - grayval1) / (missruns_c[j + 1] - missruns_c[j] + 2);
								for (int r = missruns_c[j]; r <= missruns_c[j + 1]; r++) {
									imageresultoutput.at<ushort>(r, c) = grayval1 + grayvalstep * (r - missruns_c[j] + 1);
								}
							}
						}
					}
				}
			}
		}
		else {
			//【both】
			//【计算水平方向填充值】
			cv::Mat imagereult_r(imageinput.size(), CV_16UC1);
			for (int r = 0; r < height; r++) {
				//1.获取imagemask在本行的游程
				vector<int> missruns_r = missruns_row[r];
				//2.丢失像素填充
				if (missruns_r.size() == 0) {
					//本行无丢失像素
					continue;
				}
				else if (missruns_r.size() == 2 && missruns_r[0] == 0 && missruns_r[1] == width - 1) {
					//本行像素全部丢失
					ushort* imageresultdata = imagereult_r.ptr<ushort>(r);
					for (int c = 0; c < width; c++) {
						imageresultdata[c] = grayvalglobal;
					}
				}
				else {
					//本行像素部分丢失
					int grayval1, grayval2;
					int grayval;
					ushort* imageinputdata = imageinput.ptr<ushort>(r);
					ushort* imageresultdata = imagereult_r.ptr<ushort>(r);
					if (this->ValueComputation_MissingPixel == 1) {
						//neighborminimun
						for (int j = 0; j < missruns_r.size(); j += 2) {
							if (missruns_r[j] == 0 || missruns_r[j + 1] == width - 1) {
								grayval = grayvalglobal;
							}
							else {
								grayval1 = imageinputdata[missruns_r[j] - 1];
								grayval2 = imageinputdata[missruns_r[j + 1] + 1];
								grayval = min(grayval1, grayval2);
							}
							for (int c = missruns_r[j]; c <= missruns_r[j + 1]; c++) {
								imageresultdata[c] = grayval;
							}
						}
					}
					else if (this->ValueComputation_MissingPixel == 2) {
						//neighbormaximun
						for (int j = 0; j < missruns_r.size(); j += 2) {
							if (missruns_r[j] == 0 || missruns_r[j + 1] == width - 1) {
								grayval = grayvalglobal;
							}
							else {
								grayval1 = imageinputdata[missruns_r[j] - 1];
								grayval2 = imageinputdata[missruns_r[j + 1] + 1];
								grayval = max(grayval1, grayval2);
							}
							for (int c = missruns_r[j]; c <= missruns_r[j + 1]; c++) {
								imageresultdata[c] = grayval;
							}
						}
					}
					else {
						//NeighborInterpolation
						float grayvalstep;
						for (int j = 0; j < missruns_r.size(); j += 2) {
							if (missruns_r[j] == 0 || missruns_r[j + 1] == width - 1) {
								grayval = grayvalglobal;
								for (int c = missruns_r[j]; c <= missruns_r[j + 1]; c++) {
									imageresultdata[c] = grayval;
								}
							}
							else {
								grayval1 = imageinputdata[missruns_r[j] - 1];
								grayval2 = imageinputdata[missruns_r[j + 1] + 1];
								//grayval = floor((grayval1 + grayval2)/2);    //步长
								grayvalstep = 1.0*(grayval2 - grayval1) / (missruns_r[j + 1] - missruns_r[j] + 2);
								for (int c = missruns_r[j]; c <= missruns_r[j + 1]; c++) {
									imageresultdata[c] = grayval1 + grayvalstep * (c - missruns_r[j] + 1);
								}
							}
						}
					}
				}
			}
			//【计算竖直方向填充值】
			for (int c = 0; c < width; c++) {
				//1.获取imagemask在本列的游程
				vector<int> missruns_c = missruns_col[c];
				//2.丢失像素填充
				if (missruns_c.size() == 0) {
					//本列无丢失像素
					continue;
				}
				else if (missruns_c.size() == 2 && missruns_c[0] == 0 && missruns_c[1] == height - 1) {
					//本列像素全部丢失
					for (int r = 0; r < height; r++) {
						imageresultoutput.at<ushort>(r, c) = grayvalglobal;
					}
				}
				else {
					//本列像素部分丢失
					int grayval1, grayval2, grayval3, grayval4;
					int grayval;
					if (this->ValueComputation_MissingPixel == 1) {
						//neighborminimun
						for (int j = 0; j < missruns_c.size(); j += 2) {
							if (missruns_c[j] == 0 || missruns_c[j + 1] == height - 1) {
								grayval = grayvalglobal;
								for (int r = missruns_c[j]; r <= missruns_c[j + 1]; r++) {
									imageresultoutput.at<ushort>(r, c) = grayval;
								}
							}
							else {
								grayval1 = imageinput.at<ushort>(missruns_c[j] - 1, c);
								grayval2 = imageinput.at<ushort>(missruns_c[j + 1] + 1, c);
								grayval = min(grayval1, grayval2);
								for (int r = missruns_c[j]; r <= missruns_c[j + 1]; r++) {
									imageresultoutput.at<ushort>(r, c) = min(grayval, (int)imagereult_r.at<ushort>(r, c));
								}
							}
						}
					}
					else if (this->ValueComputation_MissingPixel == 2) {
						//neighbormaximun
						for (int j = 0; j < missruns_c.size(); j += 2) {
							if (missruns_c[j] == 0 || missruns_c[j + 1] == height - 1) {
								grayval = grayvalglobal;
								for (int r = missruns_c[j]; r <= missruns_c[j + 1]; r++) {
									imageresultoutput.at<ushort>(r, c) = grayval;
								}
							}
							else {
								grayval1 = imageinput.at<ushort>(missruns_c[j] - 1, c);
								grayval2 = imageinput.at<ushort>(missruns_c[j + 1] + 1, c);
								grayval = max(grayval1, grayval2);
								for (int r = missruns_c[j]; r <= missruns_c[j + 1]; r++) {
									imageresultoutput.at<ushort>(r, c) = max(grayval, (int)imagereult_r.at<ushort>(r, c));
								}
							}
						}
					}
					else {
						//NeighborInterpolation
						float grayvalstep;
						for (int j = 0; j < missruns_c.size(); j += 2) {
							if (missruns_c[j] == 0 || missruns_c[j + 1] == height - 1) {
								grayval = grayvalglobal;
								for (int r = missruns_c[j]; r <= missruns_c[j + 1]; r++) {
									imageresultoutput.at<ushort>(r, c) = grayval;
								}
							}
							else {
								grayval1 = imageinput.at<ushort>(missruns_c[j] - 1, c);
								grayval2 = imageinput.at<ushort>(missruns_c[j + 1] + 1, c);
								//
								grayvalstep = 1.0*(grayval2 - grayval1) / (missruns_c[j + 1] - missruns_c[j] + 2);
								for (int r = missruns_c[j]; r <= missruns_c[j + 1]; r++) {
									imageresultoutput.at<ushort>(r, c) = 0.5*((grayval1 + grayvalstep * (r - missruns_c[j] + 1))+ (int)imagereult_r.at<ushort>(r, c));
								}
							}
						}
					}
				}
			}
		}
	}
	else {
		//全局模式
		imageresultoutput = imageinput.clone();
		grayvalglobal = min(max(0, grayvalglobal), 65535);
		for (int r = 0; r < height; r++) {
			ushort* imageinputdata = imageinput.ptr<ushort>(r);
			ushort* imageresultdata = imageresultoutput.ptr<ushort>(r);
			uchar* imagemaskdata = imagemask.ptr<uchar>(r);
			for (int c = 0; c < width; c++) {
				if (imagemaskdata[c] == 0) {
					imageresultdata[c] = grayvalglobal;
				}
			}
		}
	}

	//
	imagemaskoutput = cv::Mat(imagemask.size(), imagemask.type(), cv::Scalar(255));
	return true;
}




//【15】Pixelmap
void IPOneImagePixelMap::SetParametersPixelMap(ParametersPixelMap params) {
	this->Value_PixelMap = vector<cv::Point>(params.ValueLength);
	for (int i = 0; i < params.ValueLength; i++) {
		this->Value_PixelMap[i] = cv::Point(params.ValueX[i], params.ValueY[i]);
	}
	//
	this->Plane0Value_PixelMap = vector<cv::Point>(params.Plane0ValueLength);
	for (int i = 0; i < params.Plane0ValueLength; i++) {
		this->Plane0Value_PixelMap[i] = cv::Point(params.Plane0ValueX[i], params.Plane0ValueY[i]);
	}
	//
	this->Plane1Value_PixelMap = vector<cv::Point>(params.Plane1ValueLength);
	for (int i = 0; i < params.Plane1ValueLength; i++) {
		this->Plane1Value_PixelMap[i] = cv::Point(params.Plane1ValueX[i], params.Plane1ValueY[i]);
	}
	//
	this->Plane2Value_PixelMap = vector<cv::Point>(params.Plane2ValueLength);
	for (int i = 0; i < params.ValueLength; i++) {
		this->Plane2Value_PixelMap[i] = cv::Point(params.Plane2ValueX[i], params.Plane2ValueY[i]);
	}
	return;
}


bool pixelmap_countmap(vector<cv::Point> pointsinput, vector<int>& map) {
	map = vector<int>(256, 0);
	//
	//当首尾两点不是0和256时，补齐首尾两点
	if (pointsinput[0].x != 0) {
		pointsinput.insert(pointsinput.begin(), cv::Point(0, pointsinput[0].y));
	}
	if (pointsinput[pointsinput.size() - 1].x != 256) {
		pointsinput.insert(pointsinput.end(), cv::Point(256, pointsinput[pointsinput.size() - 1].y));
	}

	//计算每两个点之间线段上的映射关系
	for (int i = 0; i < pointsinput.size() - 1; i++) {
		//
		if (pointsinput[i + 1].x - pointsinput[i].x == 0) {
			continue;
		}
		//
		double k = 1.0*(pointsinput[i + 1].y - pointsinput[i].y) / (pointsinput[i + 1].x - pointsinput[i].x);
		for (int j = pointsinput[i].x; j < pointsinput[i + 1].x; j++) {
			map[j] = pointsinput[i].y + (j - pointsinput[i].x)*k;
		}
	}
	//
	return true;
}


bool IPOneImagePixelMap::IPOneImagePixelMap_CountMapGrey(vector<int>& map) {
	pixelmap_countmap(this->Value_PixelMap, map);
	return true;
}

bool IPOneImagePixelMap::IPOneImagePixelMap_CountMapColor(vector<int>& mapPlane0, vector<int>& mapPlane1, vector<int>& mapPlane2) {
	pixelmap_countmap(this->Plane0Value_PixelMap, mapPlane0);
	pixelmap_countmap(this->Plane1Value_PixelMap, mapPlane1);
	pixelmap_countmap(this->Plane2Value_PixelMap, mapPlane2);
	return true;
}


bool IPOneImagePixelMap::RunIPOneImagePixelMap(cv::Mat& imageinput, cv::Mat& imageresult, vector<int>& map, vector<int>& mapPlane0, vector<int>& mapPlane1, vector<int>& mapPlane2) {
	if (imageinput.channels() == 1) {
		return this->IPOneImagePixelMap_Grey(imageinput, imageresult, map);
	}
	else {
		return this->IPOneImagePixelMap_Color(imageinput, imageresult, mapPlane0, mapPlane1, mapPlane2);
	}
	return true;
}

bool IPOneImagePixelMap::IPOneImagePixelMap_Grey(cv::Mat& imageinput, cv::Mat& imageresult, vector<int>& map) {
	if (imageinput.channels() != 1 || imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}
	if (map.size() != 256) {
		return false;
	}

	////【实现1】
	//imageresult = Mat::zeros(imageinput.size(), imageinput.type());
	//for (int r = 0; r < imageinput.rows; r++) {
	//	for (int c = 0; c < imageinput.cols; c++) {
	//		imageresult.at<uchar>(r, c) = min(max(int(map[imageinput.at<uchar>(r, c)]), 0), 255);
	//	}
	//}

	//【实现2】
	int height = imageinput.rows;
	int width = imageinput.cols;
	imageresult = cv::Mat(imageinput.size(), imageinput.type());
	for (int r = 0; r < height; r++) {
		//
		uchar* imageinputdata = imageinput.ptr<uchar>(r);
		uchar* imageresultdata = imageresult.ptr<uchar>(r);
		//
		for (int c = 0; c < width; c++) {
			imageresultdata[c] = min(max(int(map[imageinputdata[c]]), 0), 255);
		}
	}

	return true;
}

bool IPOneImagePixelMap::IPOneImagePixelMap_Color(cv::Mat& imageinput, cv::Mat& imageresult, vector<int>& mapPlane0, vector<int>& mapPlane1, vector<int>& mapPlane2) {
	if (imageinput.channels() != 3 || imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}
	if (mapPlane0.size() != 256 || mapPlane1.size() != 256 || mapPlane2.size() != 256) {
		return false;
	}

	////【实现1】
	//imageresult = Mat::zeros(imageinput.size(), imageinput.type());
	//for (int r = 0; r < imageinput.rows; r++) {
	//	for (int c = 0; c < imageinput.cols; c++) {
	//		imageresult.at<Vec3b>(r, c)[0] = min(max(int(mapPlane0[imageinput.at<Vec3b>(r, c)[0]]), 0), 255);
	//		imageresult.at<Vec3b>(r, c)[1] = min(max(int(mapPlane1[imageinput.at<Vec3b>(r, c)[1]]), 0), 255);
	//		imageresult.at<Vec3b>(r, c)[2] = min(max(int(mapPlane2[imageinput.at<Vec3b>(r, c)[2]]), 0), 255);
	//	}
	//}


	//【实现2】
	int height = imageinput.rows;
	int width = imageinput.cols;
	imageresult = cv::Mat(imageinput.size(), imageinput.type());
	for (int r = 0; r < height; r++) {
		//
		cv::Vec3b* imageinputdata = imageinput.ptr<cv::Vec3b>(r);
		cv::Vec3b* imageresultdata = imageresult.ptr<cv::Vec3b>(r);
		//
		for (int c = 0; c < width; c++) {
			imageresultdata[c][0] = min(max(int(mapPlane0[imageinputdata[c][0]]), 0), 255);
			imageresultdata[c][1] = min(max(int(mapPlane1[imageinputdata[c][1]]), 0), 255);
			imageresultdata[c][2] = min(max(int(mapPlane2[imageinputdata[c][2]]), 0), 255);
		}
	}


	return true;
}

//【16】量化
 int CountOstuThresh_8(float* histogram,int elementnums)
{
	int i;
	int threshold = 0;                        //阈值
	double variance = 0;                                 //类间方差
	double maxvariance = 0;                              //最大方差
	double k = 0;
	double w1 = 0;                                       //背景像素比例
	double u1 = 0;                                       //背景平均灰度
	double u0 = 0;                                       //图像的平均灰度


	
	for (i = 0; i < 256; i++) {
		histogram[i]/=elementnums;                           //比例直方图
		u0 += histogram[i] * i;                           //计算图像平均灰度
	}
	//
	for (i = 0; i < 256; i++) {
		w1 += histogram[i];                             //背景比例
		k += i * histogram[i];
		u1 = k / w1;                                    //背景平均灰度
		variance = w1 / (1 - w1)*(u1 - u0)*(u1 - u0);   //求方差
		if (variance > maxvariance) {
			maxvariance = variance;
			threshold = i;                              //将最大g相应的i值作为图像的全局阈值
		}
	}

	return threshold;
}


 int CountOstuThresh_16(float* histogram, int elementnums)
 {
	 int i;
	 int threshold = 0;                        //阈值
	 double variance = 0;                                 //类间方差
	 double maxvariance = 0;                              //最大方差
	 double k = 0;
	 double w1 = 0;                                       //背景像素比例
	 double u1 = 0;                                       //背景平均灰度
	 double u0 = 0;                                       //图像的平均灰度


	 for (i = 0; i < 65536; i++) {
		 histogram[i] = 1.0*histogram[i] / elementnums;                   //比例直方图
		 u0 += histogram[i] * i;                           //计算图像平均灰度
	 }
	 //
	 for (i = 0; i < 65536; i++) {
		 w1 += histogram[i];                             //背景比例
		 k += i * histogram[i];
		 u1 = k / w1;                                    //背景平均灰度
		 variance = w1 / (1 - w1)*(u1 - u0)*(u1 - u0);           //求方差
		 if (variance > maxvariance) {
			 maxvariance = variance;
			 threshold = i;                              //将最大g相应的i值作为图像的全局阈值
		 }
	 }

	 return threshold;
 }


void IPOneImageQuantize::SetParametersQuantize(ParametersQuantize params) {
	this->levels_Quantize = params.levels; //0:2 1:4 2:8 3:16 4:32 5:64 6:128
	this->InputDepth_Quantize = params.InputDepth;
	return;
}


bool IPOneImageQuantize::RunIPOneImageQuantize(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL || this->InputDepth_Quantize == 2 || imageinput.channels()!=1) {
		return false;
	}
	//
	if (this->InputDepth_Quantize == 0) {
		//输入8grey
		//[1]计算量化级别
		double start1 = static_cast<double>(cv::getTickCount());


		int temp = pow(2, this->levels_Quantize + 1);
		vector<int> resultgrayvals(temp);
		for (int i = 0; i < temp; i++) {
			// 计算每个量化级别的灰度值
			resultgrayvals[i] = (256 / temp)*i;
		}


		time1 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
		start1 = static_cast<double>(cv::getTickCount());



		//[2]计算图像的灰度分布
		int histogram[256] = { 0 };
		int height = imageinput.rows, width = imageinput.cols;
		for (int r = 0; r < height; r++) {
			uchar* datainput = imageinput.ptr<uchar>(r);
			int c = 0;
			for (; c < width-15; c += 16) {
				__m128i pixels = _mm_loadu_si128((__m128i *)(datainput + c));
				for (int i = 0; i < 16; ++i) {
					histogram[((unsigned char*)&pixels)[i]]++;
				}
			}
			for (; c < width; c++) {
				histogram[datainput[c]]++;                      //像素直方图
			}
		}


		time2 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
		start1 = static_cast<double>(cv::getTickCount());


		//[3]计算阈值
		vector<int> thresholds{0,256};
		int nums = this->levels_Quantize+1;
		for (int i = 0; i < nums; i++) {
			sort(thresholds.begin(), thresholds.end());
			int thresholdssize = thresholds.size();
			for (int j = 0; j < thresholdssize -1; j++) {
				//在thresholds[j]到thresholds[j+1]中间插一个值
				float histogramtemp[256] = { 0 };
				int elementsizetemp = 0;
				for (int k = thresholds[j]; k < thresholds[j + 1];k++) {
					histogramtemp[k] = histogram[k];
					elementsizetemp += histogram[k];
				}
				int thresholdtemp  = min(255,max(0,CountOstuThresh_8(histogramtemp, elementsizetemp)+1));
				thresholds.push_back(thresholdtemp);
			}
		}


		time3 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
		start1 = static_cast<double>(cv::getTickCount());


		//[4]应用阈值进行量化
		sort(thresholds.begin(), thresholds.end());
		imageresult = cv::Mat(imageinput.size(),imageinput.type());
		// 初始化量化的阈值映射
		int quantized_values[256] = { 0 };
		for (int i = 0; i < 256; i++) {
			int index = std::lower_bound(thresholds.begin(), thresholds.end(), i) - thresholds.begin();
			quantized_values[i] = resultgrayvals[index - 1];
		}

		time4 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
		start1 = static_cast<double>(cv::getTickCount());
		//
//#pragma omp parallel for 
		for (int r = 0; r < height; r++) {
			uchar* datainput = imageinput.ptr<uchar>(r);
			uchar* dataimageresult = imageresult.ptr<uchar>(r);
			//
			int c = 0;
			//
			//for (; c < width - 15; c += 16) {
			//	__m128i pixels = _mm_loadu_si128((__m128i *)(datainput + c));
			//	for (int i = 0; i < 16; ++i) {
			//		dataimageresult[c]  = quantized_values[((unsigned char*)&pixels)[i]];
			//	}
			//}
			for (; c < width; c++) {
				dataimageresult[c] = quantized_values[(int)datainput[c]];
			}
		}


		time5 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
		start1 = static_cast<double>(cv::getTickCount());


	}
	else {
		//输入16grey
		int temp = pow(2, this->levels_Quantize + 1);
		vector<int> resultgrayvals(temp);
		for (int i = 0; i < temp; i++) {
			resultgrayvals[i] = (65536 / temp)*i;
		}

		//[0]
		int histogram[65536] = { 0 };
		int height = imageinput.rows, width = imageinput.cols;
		for (int r = 0; r < height; r++) {
			ushort* datainput = imageinput.ptr<ushort>(r);
			int c = 0;
			for (; c < width; c++) {
				histogram[datainput[c]]++;                      //像素直方图
			}
		}



		//[2]
		vector<int> thresholds{ 0,65536 };
		int nums = this->levels_Quantize + 1;
		for (int i = 0; i < nums; i++) {
			sort(thresholds.begin(), thresholds.end());
			int thresholdssize = thresholds.size();
			for (int j = 0; j < thresholdssize - 1; j++) {
				//在thresholds[j]到thresholds[j+1]中间插一个值
				float histogramtemp[65536] = { 0 };
				int elementsizetemp = 0;
				for (int k = thresholds[j]; k < thresholds[j + 1]; k++) {
					histogramtemp[k] = histogram[k];
					elementsizetemp += histogram[k];
				}
				int thresholdtemp = min(65535, max(0, CountOstuThresh_16(histogramtemp, elementsizetemp)));
				thresholds.push_back(thresholdtemp);
			}
		}
		//[3]
		sort(thresholds.begin(), thresholds.end());
		imageresult = cv::Mat(imageinput.size(), imageinput.type());
		//
		// 初始化量化的阈值映射
		int quantized_values[65536] = { 0 };
		for (int i = 0; i < 65536; i++) {
			int index = std::lower_bound(thresholds.begin(), thresholds.end(), i) - thresholds.begin();
			quantized_values[i] = resultgrayvals[index - 1];
		}
		//
		for (int r = 0; r < height; r++) {
			ushort* datainput = imageinput.ptr<ushort>(r);
			ushort* dataimageresult = imageresult.ptr<ushort>(r);
			for (int c = 0; c < width; c++) {
				dataimageresult[c] = quantized_values[(int)datainput[c]];
			}
		}
	}


	//
	return true;
}



//【17】采样卷积
void GetSigmaFromKernalSize_Gauss(int KernalSize, double& Sigma) {
	double Smoothing = 1.0*(KernalSize - 1) / 3;
	Sigma = sqrt(Smoothing*(Smoothing + 2)) / 2;
	return;
}

void GetKernalSizeFromSigma_Gauss(double Sigma, int& KernalSize) {
	double Smoothing = sqrt(Sigma*Sigma * 4 + 1) - 1;
	KernalSize = Smoothing * 3 + 1;
	return;
}

double gaussian(int x, int y, double sigma) {
	double exponent = -(x*x + y * y) / (2 * sigma*sigma);
	return exp(exponent) / (2 * CV_PI * sigma * sigma);
}

// 构建高斯核
cv::Mat buildGaussianKernel(int ksize, double sigma) {
	// 分配内存来存储高斯核
	cv::Mat gaussianKernel(ksize, 1, CV_64F);
	// 计算高斯核的每个元素
	for (int i = 0; i < ksize; ++i) {
		gaussianKernel.at<double>(i, 0) = gaussian(i - ksize / 2, 0, sigma);
	}
	return gaussianKernel;
}

void IPOneImageSampleConvolve::SetParametersSampleConvolve(ParametersSampleConvolve params) {
	this->SampleX_SampleConvolve = params.SampleX;
	this->SampleY_SampleConvolve = params.SampleY;
	this->kernalX_SampleConvolve = params.kernalX;
	this->kernalY_SampleConvolve = params.kernalY;
	this->SigmaX_SampleConvolve = params.SigmaX;
	this->SigmaY_SampleConvolve = params.SigmaY;
	this->InputDepth_SampleConvolve = params.InputDepth;
	return;
}

bool IPOneImageSampleConvolve::GetKernalByKernalSize(int KernalSize, int*& Kernal, int& KernalLength) {
	double Sigma;
	GetSigmaFromKernalSize_Gauss(KernalSize, Sigma);
	//
	cv::Mat kernelX = buildGaussianKernel(KernalSize, Sigma);
	double scale = 127.5 / cv::sum(kernelX)[0];
	cv::Mat scaledKernel;
	cv::convertScaleAbs(kernelX, scaledKernel, scale, 0);
	//
	KernalLength = kernelX.rows;
	Kernal = new int[KernalLength];
	for (int i = 0; i < KernalLength; i++) {
		Kernal[i] = scaledKernel.at<uchar>(i, 0);
	}
	return true;
}


bool IPOneImageSampleConvolve::GetKernalBySigma(double Sigma, int*& Kernal, int& KernalLength) {
	int KernalSize;
	GetKernalSizeFromSigma_Gauss(Sigma, KernalSize);
	//
	cv::Mat kernelX = buildGaussianKernel(KernalSize, Sigma);
	double scale = 127.5 / cv::sum(kernelX)[0];
	cv::Mat scaledKernel;
	cv::convertScaleAbs(kernelX, scaledKernel, scale, 0);
	//
	KernalLength = kernelX.rows;
	Kernal = new int[KernalLength];
	for (int i = 0; i < KernalLength; i++) {
		Kernal[i] = scaledKernel.at<uchar>(i, 0);
	}
	return true;
}



bool IPOneImageSampleConvolve::RunIPOneImageSampleConvolve(cv::Mat& imageinput, cv::Mat& imageresult, int* KernalX, int KernalXLength, int* KernalY, int KernalYLength) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL ) {
		return false;
	}
	//
	int height = imageinput.rows;
	int width = imageinput.cols;
	//
	cv::Mat KernalX_m(KernalXLength, 1, CV_8UC1);
	for (int i = 0; i < KernalXLength; i++) {
		KernalX_m.at<uchar>(i, 0) = KernalX[i];
	}
	cv::Mat KernalY_m(1, KernalYLength, CV_8UC1);
	for (int i = 0; i < KernalYLength; i++) {
		KernalY_m.at<uchar>(0, i) = KernalY[i];
	}
	// x方向上高斯
	cv::Mat resultX;
	cv::filter2D(imageinput, resultX, -1, KernalX_m);
	// y方向上高斯
	cv::Mat resultXY;
	cv::filter2D(resultX, resultXY, -1, KernalY_m);
	//
	resize(resultXY, imageresult, cv::Size(width / this->SampleX_SampleConvolve, height / this->SampleY_SampleConvolve));
	return true;
}



//【18】二次采样器（子采样）
void IPOneImageSubSampler::SetParametersSubSampler(ParametersSubSampler params) {
	this->SampleX_SubSampler = params.SampleX;
	this->SampleY_SubSampler = params.SampleY;
	this->SpatialAverage_SubSampler = params.SpatialAverage;
	this->InputDepth_SubSampler = params.InputDepth;
	return;
}
bool IPOneImageSubSampler::RunIPOneImageSubSampler(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL || imageinput.channels() != 1) {
		return false;
	}
	//
	imageresult = cv::Mat(imageinput.rows / this->SampleY_SubSampler, imageinput.cols / this->SampleX_SubSampler, imageinput.type());
	//
	if (this->SpatialAverage_SubSampler == 1) {
		int SampleXY = this->SampleX_SubSampler*this->SampleY_SubSampler;
		//取平均
		if (this->InputDepth_SubSampler == 0) {
			//输入8grey
			for (int r = 0; r < imageresult.rows; r++) {
				uchar* imageresultdata = imageresult.ptr<uchar>(r);
				for (int c = 0; c < imageresult.cols; c++) {
					//
					int grayvaladd = 0;
					for (int y = r * this->SampleY_SubSampler; y < r* this->SampleY_SubSampler + this->SampleY_SubSampler; y++) {
						for (int x = c * this->SampleX_SubSampler; x < c* this->SampleX_SubSampler + this->SampleX_SubSampler; x++) {
							grayvaladd += imageinput.at<uchar>(y, x);
						}
					}
					imageresultdata[c] = grayvaladd / SampleXY;
				}
			}
		}
		else {
			//输入16grey
			for (int r = 0; r < imageresult.rows; r++) {
				ushort* imageresultdata = imageresult.ptr<ushort>(r);
				//
				for (int c = 0; c < imageresult.cols; c++) {
					//
					int grayvaladd = 0;
					for (int y = r * this->SampleY_SubSampler; y < r* this->SampleY_SubSampler + this->SampleY_SubSampler; y++) {
						for (int x = c * this->SampleX_SubSampler; x < c* this->SampleX_SubSampler + this->SampleX_SubSampler; x++) {
							grayvaladd += imageinput.at<ushort>(y, x);
						}
					}
					imageresultdata[c] = grayvaladd / SampleXY;
				}
			}
		}
	}
	else {
		//不取平均
		//取平均
		if (this->InputDepth_SubSampler == 0) {
			//输入8grey
			for (int r = 0; r < imageresult.rows; r++) {
				uchar* imageinputdata = imageinput.ptr<uchar>(r*this->SampleY_SubSampler);
				uchar* imageresultdata = imageresult.ptr<uchar>(r);
				//
				for (int c = 0; c < imageresult.cols; c++) {
					//
					imageresultdata[c] = imageinputdata[c*this->SampleX_SubSampler];
				}
			}
		}
		else {
			//输入16grey
			for (int r = 0; r < imageresult.rows; r++) {
				ushort* imageresultdata = imageresult.ptr<ushort>(r);
				ushort* imageinputdata = imageinput.ptr<ushort>(r*this->SampleY_SubSampler);

				//
				for (int c = 0; c < imageresult.cols; c++) {
					//
					imageresultdata[c] = imageinputdata[c*this->SampleX_SubSampler];
				}
			}
		}
	}
	return true;
}







////////////////////////////////////////////////////////////////////////////////////////////////////////【Ins独有算子】
//【1】图像反转
void IPOneImageInvert::SetParametersInvert(ParametersInvert params) {
	this->InputDepth_Invert = params.InputDepth;
	return;
}


bool IPOneImageInvert::RunIPOneImageInvert(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}
	//
	imageresult = cv::Mat::zeros(imageinput.size(), imageinput.type());
	if (imageinput.channels() == 1) {
		if (this->InputDepth_Invert == 0) {
			//输入8grey
			for (int r = 0; r < imageinput.rows; r++) {
				const uchar* imageinputData = imageinput.ptr<uchar>(r);
				uchar* imageresultData = imageresult.ptr<uchar>(r);
				for (int c = 0; c < imageinput.cols; c++) {
					imageresultData[c] = 255 - imageinputData[c];
				}
			}
		}
		else {
			//输入16grey
			for (int r = 0; r < imageinput.rows; r++) {
				const ushort* imageinputData = imageinput.ptr<ushort>(r);
				ushort* imageresultData = imageresult.ptr<ushort>(r);
				for (int c = 0; c < imageinput.cols; c++) {
					imageresultData[c] = 65535 - imageinputData[c];
				}
			}
		}

		return true;
	}
	else if (imageinput.channels() == 3) {
		for (int r = 0; r < imageinput.rows; r++) {
			for (int c = 0; c < imageinput.cols; c++) {
				imageresult.at<cv::Vec3b>(r, c)[0] = 255 - imageinput.at<cv::Vec3b>(r, c)[0];
				imageresult.at<cv::Vec3b>(r, c)[1] = 255 - imageinput.at<cv::Vec3b>(r, c)[1];
				imageresult.at<cv::Vec3b>(r, c)[2] = 255 - imageinput.at<cv::Vec3b>(r, c)[2];
			}
		}
		return true;
	}
	return false;
}


//【2】边缘增强
void IPOneImageEdgeEnhance::SetParametersEdgeEnhance(ParametersEdgeEnhance params) {
	this->ProcessingMode_EdgeEnhance = params.ProcessingMode;  //1:canny 2:拉普拉斯 3：sobel
	this->ksizex_EdgeEnhance = params.ksizex;
	this->ksizey_EdgeEnhance = params.ksizey;
	this->LowThreshold_EdgeEnhance = params.LowThreshold;
	this->HighhThreshold_EdgeEnhance = params.HighhThreshold;
	this->InputDepth_EdgeEnhance = params.InputDepth;
	return;
}

bool IPOneImageEdgeEnhance::RunIPOneImageEdgeEnhance(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}
	//
	if (this->ProcessingMode_EdgeEnhance == 1) {
		//canny
		blur(imageinput, imageresult, cv::Size(this->ksizex_EdgeEnhance, this->ksizey_EdgeEnhance));
		Canny(imageresult, imageresult, this->LowThreshold_EdgeEnhance, this->HighhThreshold_EdgeEnhance);
	}
	else if (this->ProcessingMode_EdgeEnhance == 2) {
		//拉普拉斯
		if (this->ksizex_EdgeEnhance <= 1) {
			this->ksizex_EdgeEnhance = 1;
		}
		else if (this->ksizex_EdgeEnhance % 2 == 0) {
			this->ksizex_EdgeEnhance += 1;
		}
		else if (this->ksizex_EdgeEnhance > 30) {
			this->ksizex_EdgeEnhance = 31;
		}
		//
		if (this->ksizex_EdgeEnhance>min(imageinput.rows, imageinput.cols)) {
			if (min(imageinput.rows, imageinput.cols)%2 == 1) {
				this->ksizex_EdgeEnhance = min(imageinput.rows, imageinput.cols);
			}
			else {
				this->ksizex_EdgeEnhance = min(imageinput.rows, imageinput.cols)-1;
			}
		}
		//
		if (imageinput.channels() == 1) {
			cv::Mat imagefilter1;
			GaussianBlur(imageinput, imagefilter1, cv::Size(3, 3), 0, 0, cv::BORDER_DEFAULT);//高斯滤波消除噪声
			cv::Mat imagefilter;
			Laplacian(imagefilter1, imagefilter, CV_16S, this->ksizex_EdgeEnhance, 1, 0);//ksize必须正奇数
			convertScaleAbs(imagefilter, imagefilter);
			cv::normalize(imagefilter, imagefilter, 255, 0, cv::NORM_MINMAX);
			imagefilter.convertTo(imageresult, CV_8U);
			return true;
		}
		else if (imageinput.channels() == 3) {
			cv::Mat gray_image;
			cvtColor(imageinput, gray_image, cv::COLOR_RGB2GRAY);
			cv::Mat imagefilter1;
			GaussianBlur(gray_image, imagefilter1, cv::Size(3, 3), 0, 0, cv::BORDER_DEFAULT);//高斯滤波消除噪声
			cv::Mat imagefilter;
			Laplacian(imagefilter1, imagefilter, CV_16S, this->ksizex_EdgeEnhance, 1, 0); //ksize必须正奇数
			convertScaleAbs(imagefilter, imagefilter);
			cv::normalize(imagefilter, imagefilter, 255, 0, cv::NORM_MINMAX);
			imagefilter.convertTo(imageresult, CV_8U);
			return true;
		}
	}
	else {
		//sobel
		if (imageinput.channels() == 1) {
			cv::Mat Scharr_x, Scharr_y;
			Scharr(imageinput, Scharr_x, CV_16S, 1, 0, 1, 0, cv::BORDER_DEFAULT);//求x方向梯度
			convertScaleAbs(Scharr_x, Scharr_x);//计算绝对值，并将结果转换成8位
			Sobel(imageinput, Scharr_y, CV_16S, 0, 1, 1, 0, cv::BORDER_DEFAULT);//求y方向梯度
			convertScaleAbs(Scharr_y, Scharr_y);//计算绝对值，并将结果转换成8位
			addWeighted(Scharr_x, 0.5, Scharr_y, 0.5, 0, imageresult);
			return true;
		}
		else if (imageinput.channels() == 3) {
			cv::Mat gray_image;
			cvtColor(imageinput, gray_image, cv::COLOR_RGB2GRAY);
			cv::Mat Scharr_x, Scharr_y;
			Scharr(gray_image, Scharr_x, CV_16S, 1, 0, 1, 0, cv::BORDER_DEFAULT);//求x方向梯度
			convertScaleAbs(Scharr_x, Scharr_x);//计算绝对值，并将结果转换成8位
			Sobel(gray_image, Scharr_y, CV_16S, 0, 1, 1, 0, cv::BORDER_DEFAULT);//求y方向梯度
			convertScaleAbs(Scharr_y, Scharr_y);//计算绝对值，并将结果转换成8位
			addWeighted(Scharr_x, 0.5, Scharr_y, 0.5, 0, imageresult);
			return true;
		}
	}
}



//【3】Resize
void IPOneImageResize::SetParametersResize(ParametersResize params) {
	this->widthResult_Resize = params.widthResult;
	this->heightResult_Resize = params.heightResult;
	this->InputDepth_Resize = params.InputDepth;
	this->InterpolationFlag_Resize = params.interpolationFlag;
	return;
}
bool IPOneImageResize::RunIPOneImageResize(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (this->widthResult_Resize < 1 || this->heightResult_Resize < 1 || imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}

	//zhangyuantest
	//cv::setNumThreads(1);

	if (this->InterpolationFlag_Resize==0) {
		//最近邻
	    cv::resize(imageinput, imageresult, cv::Size(this->widthResult_Resize, this->heightResult_Resize), 0, 0, cv::INTER_NEAREST);
	}
	else  if (this->InterpolationFlag_Resize == 2) {
		//双三次
		cv::resize(imageinput, imageresult, cv::Size(this->widthResult_Resize, this->heightResult_Resize), 0, 0, cv::INTER_CUBIC);
	}
	else {
		//双线性
		cv::resize(imageinput, imageresult, cv::Size(this->widthResult_Resize, this->heightResult_Resize), 0, 0, cv::INTER_LINEAR);
	}


	return true;
}


bool IPOneImageResize::RunIPOneImageResize_16range(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, cv::Mat& imagemaskresult) {
	if (this->widthResult_Resize < 1 || this->heightResult_Resize < 1 ||
		imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL||
		imagemask.rows == 0 || imagemask.cols == 0 || imagemask.data == NULL ||
		imageinput.rows!= imagemask.rows || imageinput.cols != imagemask.cols){
		return false;
	}
	//
	if (this->InterpolationFlag_Resize == 0) {
		//最近邻
		cv::resize(imageinput, imageresult, cv::Size(this->widthResult_Resize, this->heightResult_Resize), 0, 0, cv::INTER_NEAREST);
		cv::resize(imagemask, imagemaskresult, cv::Size(this->widthResult_Resize, this->heightResult_Resize), 0, 0, cv::INTER_NEAREST);
	}
	else  if (this->InterpolationFlag_Resize == 2) {
		//双三次
		cv::resize(imageinput, imageresult, cv::Size(this->widthResult_Resize, this->heightResult_Resize), 0, 0, cv::INTER_CUBIC);
		cv::resize(imagemask, imagemaskresult, cv::Size(this->widthResult_Resize, this->heightResult_Resize), 0, 0, cv::INTER_CUBIC);
	}
	else {
		//双线性
		cv::resize(imageinput, imageresult, cv::Size(this->widthResult_Resize, this->heightResult_Resize), 0, 0, cv::INTER_LINEAR);
		cv::resize(imagemask, imagemaskresult, cv::Size(this->widthResult_Resize, this->heightResult_Resize), 0, 0, cv::INTER_LINEAR);
	}
	//
	int height = this->heightResult_Resize;
	int width = this->widthResult_Resize;
	//
	for (int r = 0; r < height;r++) {
		uchar* data = imagemaskresult.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			if (data[c]>0) {
				data[c] = 255;
			}
		}
	}
	return true;
}





//【4】Flip
void IPOneImageFlip::SetParametersFlip(ParametersFlip params) {
	this->flipMode_Flip = params.flipMode;  // 0：左右上下颠倒 1:上下颠倒 2：左右颠倒
	this->InputDepth_Flip = params.InputDepth;
	return;
}
bool IPOneImageFlip::RunIPOneImageFlip(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}
	//
	if (this->flipMode_Flip == 0) {
		//左右上下
		cv::flip(imageinput, imageresult, -1);
	}
	else if (this->flipMode_Flip == 1) {
		//上下
		cv::flip(imageinput, imageresult, 0);
	}
	else {
		//左右
		cv::flip(imageinput, imageresult, 1);
	}

	return true;
}




//【5】Rotate
void IPOneImageRotate::SetParametersRotate(ParametersRotate params) {
	this->rotateMode_Rotate = params.rotateMode;   //rotateCode:0:90, 1:180，2:270
	this->InputDepth_Rotate = params.InputDepth;
	return;
}

bool IPOneImageRotate::RunIPOneImageRotate(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL) {
		return false;
	}
	//
	if (this->rotateMode_Rotate == 0) {
		cv::rotate(imageinput, imageresult, cv::ROTATE_90_CLOCKWISE);
	}
	else if (this->rotateMode_Rotate == 1) {
		cv::rotate(imageinput, imageresult, cv::ROTATE_180);
	}
	else {
		cv::rotate(imageinput, imageresult, cv::ROTATE_90_COUNTERCLOCKWISE);
	}
	return true;
}




//【6】3D滤波

void IPOneImageFilter3d::SetParametersFilter3d(ParametersFilter3d params) {
	this->FilterMode_Filter3d = params.FilterMode;  //0 : 均值, 1 : 中值，2 :高斯
	this->KernelHeight_Filter3d = params.KernelHeight;
	this->KernelWidth_Filter3d = params.KernelWidth;
	GetSigmaFromKernalSize_Gauss(params.KernelWidth, this->SigmaX_Filter3d);
	GetSigmaFromKernalSize_Gauss(params.KernelHeight, this->SigmaY_Filter3d);
	this->BorderMode_Filter3d = params.BorderMode;     //0:mask图填0  1：用图像范围内的区间滤波
}


double gaussian_Filter3d(double x, double y, double sigma_x, double sigma_y) {
	double exponent = -((x * x) / (2 * sigma_x * sigma_x) + (y * y) / (2 * sigma_y * sigma_y));
	return exp(exponent) / (2 * PI * sigma_x * sigma_y);
}

// 生成高斯核
cv::Mat generate_gaussian_kernel_Filter3d(int ksizex, int ksizey, double sigmax, double sigmay) {
	cv::Mat kernel(ksizey, ksizex, CV_64F);

	// 计算核矩阵中每个位置的值
	for (int y = 0; y < ksizey; ++y) {
		for (int x = 0; x < ksizex; ++x) {
			kernel.at<double>(y, x) = gaussian_Filter3d(x - ksizex / 2, y - ksizey / 2, sigmax, sigmay);
		}
	}

	return kernel;
}


bool IPOneImageFilter3d::RunIPOneImageFilter3d(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, cv::Mat& imagemaskresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL || imagemask.data == NULL || imageinput.rows!= imagemask.rows || imageinput.cols != imagemask.cols ||
		this->KernelHeight_Filter3d%2!=1 || this->KernelWidth_Filter3d % 2 != 1) {
		return false;
	}
	
	int height = imageinput.rows;
	int width = imageinput.cols;
	//
	int halfksizeheight = this->KernelHeight_Filter3d / 2;
	int halfksizewidth = this->KernelWidth_Filter3d / 2;
	int kernalelementnum = this->KernelHeight_Filter3d*this->KernelWidth_Filter3d;
	//
	imageresult = cv::Mat(imageinput.size(), imageinput.type(), cv::Scalar(0));
	if (this->BorderMode_Filter3d==0) {
		imagemaskresult = imagemask.clone();
	}
	else {
		imagemaskresult = imagemask;
	}
	//
	if (this->FilterMode_Filter3d==0) {
		//【0 : 均值】
		if (this->BorderMode_Filter3d==0) {
			//0:mask图填0
			omp_set_num_threads(4);
           #pragma omp parallel for schedule(dynamic)
			for (int r = 0; r < height; r++) {
				ushort* inputdata = imageinput.ptr<ushort>(r);
				uchar* inputmaskdata = imagemask.ptr<uchar>(r);
				ushort* outputdata = imageresult.ptr<ushort>(r);
				uchar* outputmaskdata = imagemaskresult.ptr<uchar>(r);
				//[1]
				if (r< halfksizeheight || r>=height- halfksizeheight) {
					for (int c = 0; c < width; c++) {
						outputmaskdata[c] = 0;
					}
					continue;
				}
				//
				for (int c = 0; c < width; c++) {
					//[1]
					if (inputmaskdata[c] == 0) {
						continue;
					}
					//[2]
					if (c< halfksizewidth || c>= width- halfksizewidth) {
						outputmaskdata[c] = 0;
						continue;
					}
					//[3]
					float grayvalall = 0;
					int flag = 1;
					for (int r_ksize = r - halfksizeheight; r_ksize <= r + halfksizeheight; r_ksize++) {
						for (int c_ksize = c - halfksizewidth; c_ksize <= c + halfksizewidth; c_ksize++) {
							if (imagemask.at<uchar>(r_ksize, c_ksize)==0) {
								outputmaskdata[c] = 0;
								flag = 0;
								break;
							}
							else {
								grayvalall += imageinput.at<ushort>(r_ksize, c_ksize);
							}
						}
						if (flag == 0) {
							break;
						}
					}
					//[4]
					if (flag != 0) {
						outputdata[c] = grayvalall / kernalelementnum;
					}
				}
			}
		}
		else{
			//1:用图像范围内的区间滤波
			omp_set_num_threads(4);
            #pragma omp parallel for schedule(dynamic)
			for (int r = 0; r < height; r++) {
				ushort* inputdata = imageinput.ptr<ushort>(r);
				uchar* inputmaskdata = imagemask.ptr<uchar>(r);
				ushort* outputdata = imageresult.ptr<ushort>(r);
				uchar* outputmaskdata = imagemaskresult.ptr<uchar>(r);
				//
				for (int c = 0; c < width; c++) {
					//
					if (inputmaskdata[c]==0) {
						continue;
					}
					//
					float grayvalall = 0;
					int elementnum = 0;
					for (int r_ksize = r - halfksizeheight; r_ksize <= r + halfksizeheight; r_ksize++) {
						for (int c_ksize = c - halfksizewidth; c_ksize <= c + halfksizewidth; c_ksize++) {
							if (r_ksize >= 0 &&
								r_ksize < height&&
								c_ksize >= 0 &&
								c_ksize < width&&
								imagemask.at<uchar>(r_ksize, c_ksize) != 0) {
								grayvalall += imageinput.at<ushort>(r_ksize, c_ksize);
								elementnum++;
							}
						}
					}
					//[4]
					outputdata[c] = grayvalall / elementnum;
				}
			}
		}
	}
	else if (this->FilterMode_Filter3d == 1) {
		//【1 : 中值】
		if (this->BorderMode_Filter3d == 0) {

			//0:mask图填0
			omp_set_num_threads(4);
            #pragma omp parallel for schedule(dynamic)
			for (int r = 0; r < height; r++) {
				ushort* inputdata = imageinput.ptr<ushort>(r);
				uchar* inputmaskdata = imagemask.ptr<uchar>(r);
				ushort* outputdata = imageresult.ptr<ushort>(r);
				uchar* outputmaskdata = imagemaskresult.ptr<uchar>(r);
				//[1]
				if (r < halfksizeheight || r >= height - halfksizeheight) {
					for (int c = 0; c < width; c++) {
						outputmaskdata[c] = 0;
					}
					continue;
				}
				//
				for (int c = 0; c < width; c++) {
					//[1]
					if (inputmaskdata[c] == 0) {
						continue;
					}
					//[2]
					if (c < halfksizewidth || c >= width - halfksizewidth) {
						outputmaskdata[c] = 0;
						continue;
					}
					//[3]
					vector<ushort> grayvalall;
					int flag = 1;
					for (int r_ksize = r - halfksizeheight; r_ksize <= r + halfksizeheight; r_ksize++) {
						for (int c_ksize = c - halfksizewidth; c_ksize <= c + halfksizewidth; c_ksize++) {
							if (imagemask.at<uchar>(r_ksize, c_ksize) == 0) {
								outputmaskdata[c] = 0;
								flag = 0;
								break;
							}
							else {
								grayvalall.push_back(imageinput.at<ushort>(r_ksize, c_ksize));
							}
						}
						if (flag == 0) {
							break;
						}
					}
					//[4]
					if (flag != 0) {
						std::sort(grayvalall.begin(), grayvalall.end());
						int middle_index = grayvalall.size() / 2;
						outputdata[c] = grayvalall[middle_index];
					}
				}
			}

		}
		else {
			//1:用图像范围内的区间滤波
			omp_set_num_threads(4);
            #pragma omp parallel for schedule(dynamic)
			for (int r = 0; r < height; r++) {
				ushort* inputdata = imageinput.ptr<ushort>(r);
				uchar* inputmaskdata = imagemask.ptr<uchar>(r);
				ushort* outputdata = imageresult.ptr<ushort>(r);
				uchar* outputmaskdata = imagemaskresult.ptr<uchar>(r);
				//
				for (int c = 0; c < width; c++) {
					//
					if (inputmaskdata[c] == 0) {
						continue;
					}
					//
					vector<ushort> grayvalall;
					for (int r_ksize = r - halfksizeheight; r_ksize <= r + halfksizeheight; r_ksize++) {
						for (int c_ksize = c - halfksizewidth; c_ksize <= c + halfksizewidth; c_ksize++) {
							if (r_ksize >= 0 &&
								r_ksize < height&&
								c_ksize >= 0 &&
								c_ksize < width&&
								imagemask.at<uchar>(r_ksize, c_ksize) != 0) {
								grayvalall.push_back(imageinput.at<ushort>(r_ksize, c_ksize));
							}
						}
					}
					//[4]
					std::sort(grayvalall.begin(), grayvalall.end());
					int middle_index = grayvalall.size() / 2;
					outputdata[c] = grayvalall[middle_index];
				}
			}
		}
	}
	else {
		//【 2: 高斯】
		//计算高斯核
		cv::Mat kernal = generate_gaussian_kernel_Filter3d(this->KernelWidth_Filter3d, this->KernelHeight_Filter3d, this->SigmaX_Filter3d,this->SigmaY_Filter3d);
		//开始卷积
		if (this->BorderMode_Filter3d == 0) {
			//0:mask图填0
			omp_set_num_threads(4);
           #pragma omp parallel for schedule(dynamic)
			for (int r = 0; r < height; r++) {
				ushort* inputdata = imageinput.ptr<ushort>(r);
				uchar* inputmaskdata = imagemask.ptr<uchar>(r);
				ushort* outputdata = imageresult.ptr<ushort>(r);
				uchar* outputmaskdata = imagemaskresult.ptr<uchar>(r);
				//[1]
				if (r < halfksizeheight || r >= height - halfksizeheight) {
					for (int c = 0; c < width; c++) {
						outputmaskdata[c] = 0;
					}
					continue;
				}
				//
				for (int c = 0; c < width; c++) {
					//[1]
					if (inputmaskdata[c] == 0) {
						continue;
					}
					//[2]
					if (c < halfksizewidth || c >= width - halfksizewidth) {
						outputmaskdata[c] = 0;
						continue;
					}
					//[3]
					float grayvalall = 0;
					double coeff = 0;
					int flag = 1;
					for (int r_ksize = r - halfksizeheight; r_ksize <= r + halfksizeheight; r_ksize++) {
						for (int c_ksize = c - halfksizewidth; c_ksize <= c + halfksizewidth; c_ksize++) {
							if (imagemask.at<uchar>(r_ksize, c_ksize) == 0) {
								outputmaskdata[c] = 0;
								flag = 0;
								break;
							}
							else {
								grayvalall += imageinput.at<ushort>(r_ksize, c_ksize)*kernal.at<double>(r_ksize- (r - halfksizeheight), c_ksize-(c - halfksizewidth));
								coeff+= kernal.at<double>(r_ksize - (r - halfksizeheight), c_ksize - (c - halfksizewidth));
							}
						}
						if (flag == 0) {
							break;
						}
					}
					//[4]
					if (flag != 0) {
						outputdata[c] = grayvalall / coeff;
					}
				}
			}
		}
		else {
			//1:用图像范围内的区间滤波
			omp_set_num_threads(4);
            #pragma omp parallel for schedule(dynamic)
			for (int r = 0; r < height; r++) {
				ushort* inputdata = imageinput.ptr<ushort>(r);
				uchar* inputmaskdata = imagemask.ptr<uchar>(r);
				ushort* outputdata = imageresult.ptr<ushort>(r);
				uchar* outputmaskdata = imagemaskresult.ptr<uchar>(r);
				//
				for (int c = 0; c < width; c++) {
					//
					if (inputmaskdata[c] == 0) {
						continue;
					}
					//
					float grayvalall = 0;
					double coeff = 0;
					for (int r_ksize = r - halfksizeheight; r_ksize < r + halfksizeheight; r_ksize++) {
						for (int c_ksize = c - halfksizewidth; c_ksize < c + halfksizewidth; c_ksize++) {
							if (r_ksize >= 0 &&
								r_ksize < height&&
								c_ksize >= 0 &&
								c_ksize < width&&
								imagemask.at<uchar>(r_ksize, c_ksize) != 0) {
								grayvalall += imageinput.at<ushort>(r_ksize, c_ksize)*kernal.at<double>(r_ksize - (r - halfksizeheight), c_ksize - (c - halfksizewidth));
								coeff += kernal.at<double>(r_ksize - (r - halfksizeheight), c_ksize - (c - halfksizewidth));
							}
						}
					}
					//[4]
					outputdata[c] = grayvalall / coeff;
				}
			}
		}

	}
	return true;
}













//【7】3D填充

void IPOneImageFill3d::SetParametersFill3d(ParametersFill3d params) {
	this->ValueMode_Fill3d = params.ValueMode;           //0 : Fixed, 1 : Min，2 :Max  3:average 4:median
	this->KernelHeight_Fill3d = params.KernelHeight;
	this->KernelWidth_Fill3d = params.KernelWidth;
	this->FixedGlobalValue_Fill3d = params.FixedGlobalValue;
}



bool IPOneImageFill3d::RunIPOneImageFill3d(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, cv::Mat& imagemaskresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL || imagemask.data == NULL || imageinput.rows != imagemask.rows || imageinput.cols != imagemask.cols ||
		this->KernelHeight_Fill3d % 2 != 1 || this->KernelWidth_Fill3d % 2 != 1) {
		return false;
	}

	int height = imageinput.rows;
	int width = imageinput.cols;
	//
	int halfksizeheight = this->KernelHeight_Fill3d / 2;
	int halfksizewidth = this->KernelWidth_Fill3d / 2;
	int kernalelementnum = this->KernelHeight_Fill3d*this->KernelWidth_Fill3d;
	//
	imageresult = imageinput.clone();
	imagemaskresult = imagemask.clone();
	//
		
	if (this->ValueMode_Fill3d == 0) {
		//【0 : Fixed】
		vector<ushort> grayvalall(this->KernelHeight_Fill3d*this->KernelWidth_Fill3d);
		int pixelsnum = 0;
		//
		for (int r = 0; r < height; r++) {
			ushort* inputdata = imageinput.ptr<ushort>(r);
			uchar* inputmaskdata = imagemask.ptr<uchar>(r);
			ushort* outputdata = imageresult.ptr<ushort>(r);
			uchar* outputmaskdata = imagemaskresult.ptr<uchar>(r);
			//
			for (int c = 0; c < width; c++) {
				//
				if (inputmaskdata[c] != 0) {
					continue;
				}
				//
				pixelsnum = 0;
				for (int r_ksize = r - halfksizeheight; r_ksize <= r + halfksizeheight; r_ksize++) {
					for (int c_ksize = c - halfksizewidth; c_ksize <= c + halfksizewidth; c_ksize++) {
						if (r_ksize >= 0 &&
							r_ksize < height&&
							c_ksize >= 0 &&
							c_ksize < width&&
							imagemask.at<uchar>(r_ksize, c_ksize) != 0) {
							grayvalall[pixelsnum++] = imageinput.at<ushort>(r_ksize, c_ksize);
						}
					}
				}
				//[4]
				if (pixelsnum > 0) {
					outputmaskdata[c] = 1;
					outputdata[c] = this->FixedGlobalValue_Fill3d;
				}
			}
		}
	}
	else if (this->ValueMode_Fill3d == 1) {
		//【1 : Min】
		vector<ushort> grayvalall(this->KernelHeight_Fill3d*this->KernelWidth_Fill3d);
		int pixelsnum = 0;
		//
		for (int r = 0; r < height; r++) {
			ushort* inputdata = imageinput.ptr<ushort>(r);
			uchar* inputmaskdata = imagemask.ptr<uchar>(r);
			ushort* outputdata = imageresult.ptr<ushort>(r);
			uchar* outputmaskdata = imagemaskresult.ptr<uchar>(r);
			//
			for (int c = 0; c < width; c++) {
				//
				if (inputmaskdata[c] != 0) {
					continue;
				}
				//
				pixelsnum = 0;
				for (int r_ksize = r - halfksizeheight; r_ksize <= r + halfksizeheight; r_ksize++) {
					for (int c_ksize = c - halfksizewidth; c_ksize <= c + halfksizewidth; c_ksize++) {
						if (r_ksize >= 0 &&
							r_ksize < height&&
							c_ksize >= 0 &&
							c_ksize < width&&
							imagemask.at<uchar>(r_ksize, c_ksize) != 0) {
							grayvalall[pixelsnum++] = imageinput.at<ushort>(r_ksize, c_ksize);
						}
					}
				}
				//[4]
				if (pixelsnum > 0) {
					outputmaskdata[c] = 1;
					outputdata[c] = *min_element(grayvalall.begin(), grayvalall.begin() + pixelsnum);
				}
			}
		}
	}
	else if (this->ValueMode_Fill3d == 2) {
		//【2 : Max】
		vector<ushort> grayvalall(this->KernelHeight_Fill3d*this->KernelWidth_Fill3d);
		int pixelsnum = 0;
		//
		for (int r = 0; r < height; r++) {
			ushort* inputdata = imageinput.ptr<ushort>(r);
			uchar* inputmaskdata = imagemask.ptr<uchar>(r);
			ushort* outputdata = imageresult.ptr<ushort>(r);
			uchar* outputmaskdata = imagemaskresult.ptr<uchar>(r);
			//
			for (int c = 0; c < width; c++) {
				//
				if (inputmaskdata[c] != 0) {
					continue;
				}
				//
				pixelsnum = 0;
				for (int r_ksize = r - halfksizeheight; r_ksize <= r + halfksizeheight; r_ksize++) {
					for (int c_ksize = c - halfksizewidth; c_ksize <= c + halfksizewidth; c_ksize++) {
						if (r_ksize >= 0 &&
							r_ksize < height&&
							c_ksize >= 0 &&
							c_ksize < width&&
							imagemask.at<uchar>(r_ksize, c_ksize) != 0) {
							grayvalall[pixelsnum++] = imageinput.at<ushort>(r_ksize, c_ksize);
						}
					}
				}
				//[4]
				if (pixelsnum > 0) {
					outputmaskdata[c] = 1;
					outputdata[c] = *max_element(grayvalall.begin(), grayvalall.begin()+ pixelsnum);
				}
			}
		}
	}
	else if (this->ValueMode_Fill3d == 3) {
		//【3 : Average】
		vector<ushort> grayvalall(this->KernelHeight_Fill3d*this->KernelWidth_Fill3d);
		int pixelsnum = 0;
		for (int r = 0; r < height; r++) {
			ushort* inputdata = imageinput.ptr<ushort>(r);
			uchar* inputmaskdata = imagemask.ptr<uchar>(r);
			ushort* outputdata = imageresult.ptr<ushort>(r);
			uchar* outputmaskdata = imagemaskresult.ptr<uchar>(r);
			//
			for (int c = 0; c < width; c++) {
				//
				if (inputmaskdata[c] != 0) {
					continue;
				}
				//
				pixelsnum = 0;
				for (int r_ksize = r - halfksizeheight; r_ksize <= r + halfksizeheight; r_ksize++) {
					for (int c_ksize = c - halfksizewidth; c_ksize <= c + halfksizewidth; c_ksize++) {
						if (r_ksize >= 0 &&
							r_ksize < height&&
							c_ksize >= 0 &&
							c_ksize < width&&
							imagemask.at<uchar>(r_ksize, c_ksize) != 0) {
							grayvalall[pixelsnum++] = imageinput.at<ushort>(r_ksize, c_ksize);
						}
					}
				}
				//[4]
				if (pixelsnum > 0) {
					outputmaskdata[c] = 255;
					outputdata[c] = std::accumulate(grayvalall.begin(), grayvalall.begin()+ pixelsnum, 0) / pixelsnum;
				}
			}
		}
	}
	else {
		//【4 : Median】
		vector<ushort> grayvalall(this->KernelHeight_Fill3d*this->KernelWidth_Fill3d);
		int pixelsnum = 0;
		for (int r = 0; r < height; r++) {
			ushort* inputdata = imageinput.ptr<ushort>(r);
			uchar* inputmaskdata = imagemask.ptr<uchar>(r);
			ushort* outputdata = imageresult.ptr<ushort>(r);
			uchar* outputmaskdata = imagemaskresult.ptr<uchar>(r);
			//
			for (int c = 0; c < width; c++) {
				//
				if (inputmaskdata[c] != 0) {
					continue;
				}
				//
				pixelsnum = 0;
				for (int r_ksize = r - halfksizeheight; r_ksize <= r + halfksizeheight; r_ksize++) {
					for (int c_ksize = c - halfksizewidth; c_ksize <= c + halfksizewidth; c_ksize++) {
						if (r_ksize >= 0 &&
							r_ksize < height&&
							c_ksize >= 0 &&
							c_ksize < width&&
							imagemask.at<uchar>(r_ksize, c_ksize) != 0) {
							grayvalall[pixelsnum] = imageinput.at<ushort>(r_ksize, c_ksize);
							pixelsnum++;
						}
					}
				}
				//[4]
				if (pixelsnum >0) {
					outputmaskdata[c] = 1;
					std::sort(grayvalall.begin(), grayvalall.begin()+ pixelsnum);
					int middle_index = pixelsnum / 2;
					outputdata[c] = grayvalall[middle_index];
				}
			}
		}
	}
	return true;
}







//【导向滤波】
void IPOneImageGuidedFilter::SetParametersGuidedFilter(ParametersGuidedFilter params) {
	this->kernalradius_guidedfilter = params.kernalradius;
	this->sigma_guidedfilter = params.sigma;
	this->InputDepth_guidedfilter = params.InputDepth;
}


void FillLeftAndRight_Mirror_SSE(vector<float> &Array, int Length, int Radius)
{
	int X = 0;
	for (; X < Radius; ++X) {
		Array[X] = Array[Radius + (Radius - X)];
	}
	for (X = Length + Radius; X < Array.size(); ++X)
	{
		Array[X] = Array[(Length + Radius) - (X - (Length + Radius)) - 1];
	}
}

int IM_GetMirrorPos(int Length, int Pos)
{
	if (Pos < 0)
		return -Pos;
	else if (Pos >= Length)
		return Length + Length - Pos - 2;
	else
		return Pos;
}

float SumofArray_C(vector<float> Array, int Length)
{
	float Sum = 0;
	for (int X = 0; X < Length; X++)
	{
		Sum += Array[X];
	}
	return Sum;
}

//处理单通道32位图
bool IM_BoxBlur_32grey(cv::Mat ImageInput, cv::Mat& ImageResult, int Radius)
{
	// 创建一个和输入图像大小相同的输出图像，类型相同
	ImageResult = cv::Mat(ImageInput.size(), ImageInput.type());
	//
	float *Src = ImageInput.ptr<float>(0);
	float *Dest = ImageResult.ptr<float>(0);
	int Width = ImageInput.cols;
	int Height = ImageInput.rows;
	int Stride = ImageInput.step;
	//基本有效性检查
	if ((Src == NULL) || (Dest == NULL))                       return 0;
	if ((Width <= 0) || (Height <= 0) || (Radius <= 0))        return 0;
	if (Radius < 1)                                            return 0;
	//由于镜像边界处理，半径不能大于图像的宽度或高度减去1
	Radius = min(min(Radius, Width - 1), Height - 1);
	//计算模糊核的样本总数，平方的半径加1表示窗口大小
	int SampleAmount = (2 * Radius + 1) * (2 * Radius + 1);
	float Inv = 1.0 / SampleAmount;
	//分配内存来存储列累计值
	vector<float>ColValue(Width + Radius + Radius);
	int * ColOffset = (int *)malloc((Width + Radius + Radius) * sizeof(int));
	if (ColOffset == NULL)
	{
		if (ColOffset != NULL)    free(ColOffset);
		return 0;
	}
	for (int Y = 0; Y < Height + Radius + Radius; Y++) {
		ColOffset[Y] = IM_GetMirrorPos(Height, Y - Radius);
	}
	//
	for (int Y = 0; Y < Height; Y++)
	{
		float *LinePD = Dest + Y * Width;
		//【1】计算积分图（列值累积）
		if (Y == 0)
		{
			// 对每一行的窗口进行遍历和计算（上下边缘）
			for (int Z = -Radius; Z <= Radius; Z++)
			{
				float *LinePS = Src + ColOffset[Z + Radius] * Width;
				int BlockSize = 4, Block = Width / BlockSize;
				int X = 0;
				for (X = 0; X < Block * BlockSize; X += BlockSize)
				{
					float *DestP = ColValue.data() + X + Radius;
					__m128 Sample = _mm_load_ps(LinePS + X);
					_mm_store_ps(DestP, _mm_add_ps(_mm_load_ps(DestP), Sample));
				}

				for (; X < Width; X++)
				{
					ColValue[X + Radius] += LinePS[X];                                            //    更新列数据
				}
			}
		}
		else
		{
			// 当前行需要移除上一行数据并添加新的一行数据
			float *RowMoveOut = Src + ColOffset[Y - 1] * Width;                //    即将减去的那一行的首地址
			float *RowMoveIn = Src + ColOffset[Y + Radius + Radius] * Width;    //    即将加上的那一行的首地址			//
			int BlockSize = 4, Block = Width / BlockSize;
			int X = 0;
			for (X = 0; X < Block * BlockSize; X += BlockSize)
			{
				float *DestP = ColValue.data() + X + Radius;
				__m128 MoveOut = _mm_load_ps(RowMoveOut + X);
				__m128 MoveIn = _mm_load_ps(RowMoveIn + X);
				__m128 Diff = _mm_sub_ps(MoveIn, MoveOut);                        //    注意这个有负数也有正数的，有负数时转换为32位是不能用_mm_unpackxx_epi16体系的函数
				_mm_store_ps(DestP, _mm_add_ps(_mm_load_ps(DestP), Diff));
			}
			for (; X < Width; X++)
			{
				ColValue[X + Radius] -= (RowMoveOut[X] - RowMoveIn[X]);                                            //    更新列数据
			}
		}
		//
		// 【2】计算均值
		FillLeftAndRight_Mirror_SSE(ColValue, Width, Radius);
		float LastSum = SumofArray_C(ColValue, Radius * 2 + 1);                //    处理每行第一个数据
		LinePD[0] = LastSum * Inv;
		//
		int BlockSize = 4, Block = (Width - 1) / BlockSize;
		__m128 OldSum = _mm_set1_ps(LastSum);
		__m128 Inv128 = _mm_set1_ps(Inv);
		__m128 zeros128 = _mm_set1_ps(0.0);
		int X = 1;
		for (X = 1; X < Block * BlockSize + 1; X += BlockSize)
		{
			__m128 ColValueOut = _mm_load_ps(ColValue.data() + X - 1);
			__m128 ColValueIn = _mm_load_ps(ColValue.data() + X + Radius + Radius);
			__m128 ColValueDiff = _mm_sub_ps(ColValueIn, ColValueOut);                            //    P3 P2 P1 P0                                                
			//
			__m128 aa = _mm_shuffle_ps(ColValueDiff, ColValueDiff, _MM_SHUFFLE(2, 1, 0, 3));
			aa = _mm_insert_ps(aa, zeros128, 0x00);
			__m128 Value_Temp = _mm_add_ps(ColValueDiff, aa);  // P3+P2 P2+P1 P1+P0 P0
			aa = _mm_shuffle_ps(Value_Temp, Value_Temp, _MM_SHUFFLE(1, 0, 3, 3));
			aa = _mm_insert_ps(aa, zeros128, 0x00);
			aa = _mm_insert_ps(aa, zeros128, 0x10);
			__m128 Value = _mm_add_ps(Value_Temp, aa);   // P3+P2+P1+P0 P2+P1+P0 P1+P0 P0
			//
			__m128 NewSum = _mm_add_ps(OldSum, Value);
			OldSum = _mm_shuffle_ps(NewSum, NewSum, _MM_SHUFFLE(3, 3, 3, 3));
			__m128 Mean = _mm_mul_ps(NewSum, Inv128);
			_mm_store_ps(LinePD + X, Mean);
		}
		//
		for (; X < Width; X++)
		{
			float NewSum = LastSum - ColValue[X - 1] + ColValue[X + Radius + Radius];
			LinePD[X] = NewSum * Inv;
			LastSum = NewSum;
		}
	}
	//free(ColValue);
	free(ColOffset);
	return 1;

}



bool IPOneImageGuidedFilter::RunIPOneImageGuidedFilter(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 ||
		imageinput.cols == 0 ||
		imageinput.data == NULL ||
		this->kernalradius_guidedfilter < 0 ||
		this->sigma_guidedfilter < 0) {
		return false;
	}
	if (this->InputDepth_guidedfilter==0) {
		cv::Mat imageinput32, imageinput32clone;
		imageinput.convertTo(imageinput32, CV_32FC1, 1.0 / 255.0);
		imageinput32clone = imageinput32;
		//
		cv::Mat mean_I;
		IM_BoxBlur_32grey(imageinput32, mean_I, this->kernalradius_guidedfilter);
		cv::Mat mean_P = mean_I;
		cv::Mat mean_IP;
		IM_BoxBlur_32grey(imageinput32.mul(imageinput32), mean_IP, this->kernalradius_guidedfilter);
		cv::Mat cov_IP = mean_IP - mean_I.mul(mean_P);
		cv::Mat mean_II = mean_IP;
		cv::Mat var_I = mean_II - mean_I.mul(mean_I);
		cv::Mat var_IP = mean_IP - mean_I.mul(mean_P);
		cv::Mat a = cov_IP / (var_I + this->sigma_guidedfilter);
		cv::Mat b = mean_P - a.mul(mean_I);
		cv::Mat mean_a;
		IM_BoxBlur_32grey(a, mean_a, this->kernalradius_guidedfilter);
		cv::Mat mean_b;
		IM_BoxBlur_32grey(b, mean_b, this->kernalradius_guidedfilter);
		//步骤五：生成输出矩阵
		imageresult = mean_a.mul(imageinput) + mean_b;
		//
		imageresult.convertTo(imageresult, CV_8UC1, 255.0);
	}
	else if (this->InputDepth_guidedfilter == 1) {
		cv::Mat imageinput32, imageinput32clone;
		imageinput.convertTo(imageinput32, CV_32FC1, 1.0 / 65535.0);
		imageinput32clone = imageinput32;
		//
		cv::Mat mean_I;
		IM_BoxBlur_32grey(imageinput32, mean_I, this->kernalradius_guidedfilter);
		cv::Mat mean_P = mean_I;
		cv::Mat mean_IP;
		IM_BoxBlur_32grey(imageinput32.mul(imageinput32), mean_IP, this->kernalradius_guidedfilter);
		cv::Mat cov_IP = mean_IP - mean_I.mul(mean_P);
		cv::Mat mean_II = mean_IP;
		cv::Mat var_I = mean_II - mean_I.mul(mean_I);
		cv::Mat var_IP = mean_IP - mean_I.mul(mean_P);
		cv::Mat a = cov_IP / (var_I + this->sigma_guidedfilter);
		cv::Mat b = mean_P - a.mul(mean_I);
		cv::Mat mean_a;
		IM_BoxBlur_32grey(a, mean_a, this->kernalradius_guidedfilter);
		cv::Mat mean_b;
		IM_BoxBlur_32grey(b, mean_b, this->kernalradius_guidedfilter);
		//步骤五：生成输出矩阵
		imageresult = mean_a.mul(imageinput) + mean_b;
		//
		imageresult.convertTo(imageresult, CV_16UC1, 65535);
	}
	return true;
}





//【找排序第n滤波】
//class IPOneImageFindNNxM :public InsVision2DBase {
//public:
//	cv::Mat kernal_MaxNxM;
//	int KernelHeight_MaxNxM;
//	int KernelWidth_MaxNxM;
//	int InputDepth_MaxNxM;
//	//
//	int indexn;
//public:
//	void SetParametersFindNNxM(ParametersFindNNxM params);
//	bool RunIPOneImageFindNNxM(cv::Mat& imageinput, cv::Mat& imageresult);
//};

bool QuickFindnFluter_8_mask(cv::Mat& OriImage, cv::Mat& ResImage, cv::Mat& kernal,int indexn)
{
	if (OriImage.channels() != 1) {
		return false;
	}
	//
	int temp = 0;
	vector<cv::Point> mask0;
	for (int r = 0; r < kernal.rows; r++) {
		for (int c = 0; c < kernal.cols; c++) {
			if (kernal.at<uchar>(r, c) != 0) {
				temp++;
			}
			else {
				mask0.push_back(cv::Point(r, c));
			}
		}
	}
	if (indexn < 0 || indexn >= temp) {
		return false;
	}
	//
	int sizex = kernal.cols;
	int sizey = kernal.rows;
	//
	ResImage = OriImage.clone();
	//
	int height = OriImage.rows;   //height是行，对应下面的x
	int width = OriImage.cols;   //width是列，对应下面的n
	int *Histogram = new int[256];
	memset(Histogram, 0, 256 * sizeof(int));
	int radius_x = sizex / 2;    //半径
	int radius_y = sizey / 2;    //半径
	//
	
	int *MissingValues = new int[mask0.size()];
	int MissingValuesNum = mask0.size();
	//
	int median = 0;     //保存直方图中的中值对应的像素
	int mNum = 0;       //保存小于中值像素median的总个数
	int left = 0;       //最左列将要移除的
	int right = 0;      //最右边将要加入的
	//处理边界，边界没法进行中值滤波，因此将边界所有像素赋值给ResImage
	for (int i = radius_y; i < height - radius_y; i++)  //height是行，对应x从上至下
	{
		//初始化Histogram
		memset(Histogram, 0, 256 * sizeof(int));
		for (int k = i - radius_y; k <= i + radius_y; k++) {
			for (int h = 0; h < sizex; h++) {
				Histogram[OriImage.at<uchar>(k, h)]++;
			}
		}

		//不在mask内的元素
		for (int m = 0; m < MissingValuesNum; m++) {
			MissingValues[m] = (OriImage.at<uchar>(cv::Point(0, i - radius_y) + mask0[m]));
		}
		for (int m = 0; m < MissingValuesNum; m++) {
			Histogram[MissingValues[m]]--;
		}
		//
		//median = FindMedian_missingvalues(Histogram, 256, medianindex, mNum, missingvalues);
		median = FindMedian(Histogram, 256, indexn, mNum);
		for (int m = 0; m < MissingValuesNum; m++) {
			Histogram[MissingValues[m]]++;
		}

		ResImage.at<uchar>(i, radius_x) = median;


		for (int j = radius_x; j < width - radius_x; j++)   //width是列，对应y从左至右
		{
			//j在radius处，直方图已求，跳过
			if (j == radius_x) {
				continue;
			}
			//根据算法，中心向右移动一位，将最左列的数移除直方图中
			for (int k = i - radius_y; k <= i + radius_y; k++)
			{
				left = OriImage.at<uchar>(k, j - 1 - radius_x);
				Histogram[left]--;
			}

			//根据算法，中心向右移动一位，将最右侧的数移入直方图中
			for (int k = i - radius_y; k <= i + radius_y; k++)
			{
				right = OriImage.at<uchar>(k, j + radius_x);
				Histogram[right]++;
			}

			//去除不在mask内的元素
			for (int m = 0; m < MissingValuesNum; m++) {
				MissingValues[m] = (OriImage.at<uchar>(cv::Point(j - radius_x, i - radius_y) + mask0[m]));
			}
			for (int m = 0; m < MissingValuesNum; m++) {
				Histogram[MissingValues[m]]--;
			}

			//median = FindMedian_missingvalues(Histogram, 256, medianindex, mNum, missingvalues);
			median = FindMedian(Histogram, 256, indexn, mNum);

			for (int m = 0; m < MissingValuesNum; m++) {
				Histogram[MissingValues[m]]++;
			}

			ResImage.at<uchar>(i, j) = median;

		}
	}

	delete[] Histogram;
}

bool QuickFindnFluter_16_mask(cv::Mat& OriImage, cv::Mat& ResImage, cv::Mat& kernal,int indexn)
{
	if (OriImage.channels() != 1) {
		return false;
	}
	//
	int temp = 0;
	vector<cv::Point> mask0;
	for (int r = 0; r < kernal.rows; r++) {
		for (int c = 0; c < kernal.cols; c++) {
			if (kernal.at<uchar>(r, c) != 0) {
				temp++;
			}
			else {
				mask0.push_back(cv::Point(r, c));
			}
		}
	}
	if (indexn < 0 || indexn >= temp) {
		return false;
	}
	//
	int sizex = kernal.cols;
	int sizey = kernal.rows;
	//
	ResImage = OriImage.clone();
	//
	int height = OriImage.rows;   //height是行，对应下面的x
	int width = OriImage.cols;   //width是列，对应下面的n
	int *Histogram = new int[65536];
	memset(Histogram, 0, 65536 * sizeof(int));
	int radius_x = sizex / 2;    //半径
	int radius_y = sizey / 2;    //半径
	//
	
	int *MissingValues = new int[mask0.size()];
	int MissingValuesNum = mask0.size();
	//
	//
	int median = 0;     //保存直方图中的中值对应的像素
	int mNum = 0;       //保存小于中值像素median的总个数
	int left = 0;       //最左列将要移除的
	int right = 0;      //最右边将要加入的
	//处理边界，边界没法进行中值滤波，因此将边界所有像素赋值给ResImage
	for (int i = radius_y; i < height - radius_y; i++)  //height是行，对应x从上至下
	{
		//初始化Histogram
		memset(Histogram, 0, 65536 * sizeof(int));
		for (int k = i - radius_y; k <= i + radius_y; k++) {
			for (int h = 0; h < sizex; h++) {
				Histogram[OriImage.at<ushort>(k, h)]++;
			}
		}

		//不在mask内的元素
		for (int m = 0; m < MissingValuesNum; m++) {
			MissingValues[m] = (OriImage.at<ushort>(cv::Point(0, i - radius_y) + mask0[m]));
		}
		for (int m = 0; m < MissingValuesNum; m++) {
			Histogram[MissingValues[m]]--;
		}
		//
		//median = FindMedian_missingvalues(Histogram, 256, medianindex, mNum, missingvalues);
		median = FindMedian(Histogram, 65536, indexn, mNum);
		for (int m = 0; m < MissingValuesNum; m++) {
			Histogram[MissingValues[m]]++;
		}

		ResImage.at<ushort>(i, radius_x) = median;


		for (int j = radius_x; j < width - radius_x; j++)   //width是列，对应y从左至右
		{
			//j在radius处，直方图已求，跳过
			if (j == radius_x) {
				continue;
			}
			//根据算法，中心向右移动一位，将最左列的数移除直方图中
			for (int k = i - radius_y; k <= i + radius_y; k++)
			{
				left = OriImage.at<ushort>(k, j - 1 - radius_x);
				Histogram[left]--;
			}

			//根据算法，中心向右移动一位，将最右侧的数移入直方图中
			for (int k = i - radius_y; k <= i + radius_y; k++)
			{
				right = OriImage.at<ushort>(k, j + radius_x);
				Histogram[right]++;
			}

			//去除不在mask内的元素
			for (int m = 0; m < MissingValuesNum; m++) {
				MissingValues[m] = (OriImage.at<ushort>(cv::Point(j - radius_x, i - radius_y) + mask0[m]));
			}
			for (int m = 0; m < MissingValuesNum; m++) {
				Histogram[MissingValues[m]]--;
			}

			//median = FindMedian_missingvalues(Histogram, 256, medianindex, mNum, missingvalues);
			median = FindMedian(Histogram, 65536, indexn, mNum);

			for (int m = 0; m < MissingValuesNum; m++) {
				Histogram[MissingValues[m]]++;
			}

			ResImage.at<ushort>(i, j) = median;

		}
	}

	delete[] Histogram;
}


void IPOneImageFindNNxM::SetParametersFindNNxM(ParametersFindNNxM params) {
	this->KernelHeight_FindNNxM = params.KernelHeight;
	this->KernelWidth_FindNNxM = params.KernelWidth;
	this->InputDepth_FindNNxM = params.InputDepth;
	this->indexn = params.IndexN;
	//
	this->kernal_FindNNxM = cv::Mat(this->KernelHeight_FindNNxM, this->KernelWidth_FindNNxM, CV_8UC1);
	for (int i = 0; i < params.KernelHeight*params.KernelWidth; i++) {
		this->kernal_FindNNxM.at<uchar>(i / this->KernelWidth_FindNNxM, i%this->KernelWidth_FindNNxM) = params.kernaldata[i];
	}
	return;
}


bool IPOneImageFindNNxM::RunIPOneImageFindNNxM(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.rows == 0 || imageinput.cols == 0 || imageinput.data == NULL || this->kernal_FindNNxM.cols == 0) {
		return false;
	}
	//
	if (this->InputDepth_FindNNxM == 0) {
		//输入8grey
		return QuickFindnFluter_8_mask(imageinput, imageresult, this->kernal_FindNNxM,this->indexn);
	}
	else {
		//输入16grey
		return QuickFindnFluter_16_mask(imageinput, imageresult, this->kernal_FindNNxM, this->indexn);
	}
	return true;

}
