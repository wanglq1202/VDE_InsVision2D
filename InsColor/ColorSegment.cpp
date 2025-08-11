#include"pch.h"
#include "ColorSegment.h"


ColorSegmentTool::ColorSegmentTool() {
	datagrayvalmap.resize(256);
	//
	for (int i = 0; i < 256; i++) {
		float inv = 1.0f*i / 255;
		datagrayvalmap[i] = inv;
	}
	//
	Rdatagrayvalmap.resize(256);
	Gdatagrayvalmap.resize(256);
	Bdatagrayvalmap.resize(256);
}



void ColorSegmentTool::SetParameters(int overlayColorPlaneR_, int overlayColorPlaneG_, int overlayColorPlaneB_) {
	this->overlayColorPlaneR = (uchar)max(0, min(255, overlayColorPlaneR_));
	this->overlayColorPlaneG = (uchar)max(0, min(255, overlayColorPlaneG_));
	this->overlayColorPlaneB = (uchar)max(0, min(255, overlayColorPlaneB_));
	//
	int R = this->overlayColorPlaneR;
	int G = this->overlayColorPlaneG;
	int B = this->overlayColorPlaneB;
	//
	float inv;
	for (int i = 0; i < 256; i++) {
		inv = this->datagrayvalmap[i];
		this->Rdatagrayvalmap[i] = inv * R;
		this->Gdatagrayvalmap[i] = inv * G;
		this->Bdatagrayvalmap[i] = inv * B;
	}
}







bool ColorSegmentTool::SetInputImage(ccInsImage& Image) {
	start = static_cast<double>(cv::getTickCount());
	//
	if (Image.height > 0 && Image.width > 0 && Image.channels == 3) {
		this->ImageInputRGB = cv::Mat(Image.height, Image.width, CV_8UC3, Image.data, Image.stride);
		//TransBGRToHSI(this->ImageInputRGB, this->ImageInputHSI);
		this->ImageInputHSI = cv::Mat(0,0, CV_8UC3);
		time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		return true;
	}
	return false;
}



//0:RGB   1:HSI
bool ColorSegmentTool::AddColorRange(ccInsColorRange& colorrange) {
	//colorrange.lowthreshR_H = colorrange.planeRangeB_I.lowthresh;
	//colorrange.highthreshR_H = colorrange.planeRangeB_I.highthresh;
	//colorrange.lowthreshG_S = colorrange.planeRangeG_S.lowthresh;
	//colorrange.highthreshG_S = colorrange.planeRangeG_S.highthresh;
	//colorrange.lowthreshB_I = colorrange.planeRangeR_H.lowthresh;
	//colorrange.highthreshB_I = colorrange.planeRangeR_H.highthresh;
	//
	this->ColorRanges.push_back(colorrange);
	return true;
}  





bool ColorSegmentTool::SetColorRange(int index, ccInsColorRange colorrange) {
	if (index >= 0 && index <= this->ColorRanges.size() - 1) {
		//colorrange.lowthreshR_H = colorrange.planeRangeB_I.lowthresh;
		//colorrange.highthreshR_H = colorrange.planeRangeB_I.highthresh;
		//colorrange.lowthreshG_S = colorrange.planeRangeG_S.lowthresh;
		//colorrange.highthreshG_S = colorrange.planeRangeG_S.highthresh;
		//colorrange.lowthreshB_I = colorrange.planeRangeR_H.lowthresh;
		//colorrange.highthreshB_I = colorrange.planeRangeR_H.highthresh;
		//
		this->ColorRanges[index] = colorrange;
		//
		return true;
	}
	return false;
}




bool ColorSegmentTool::VisitColorRange(int index, ccInsColorRange& colorrangeobj) {
	if (index >= 0 && index <= this->ColorRanges.size() - 1) {
		colorrangeobj = this->ColorRanges[index];
		return true;
	}
	return false;
}





bool ColorSegmentTool::DeleteColorRange(int index) {
	if (index >= 0 && index <= this->ColorRanges.size() - 1) {
		//
		this->ColorRanges.erase(this->ColorRanges.begin()+index);

		return true;
	}
	return false;
}

                 


void ColorSegmentTool::ClearColorRanges() {
	this->ColorRanges.clear();
}



//bool ColorSegmentTool::Run() {
//	Mat imageinputRGB;
//	Mat imageinputHSI;
//	if (this->flagMask == 0) {
//		imageinputRGB = this->ImageInputRGB.clone();
//		imageinputHSI = this->ImageInputHSI.clone();
//	}
//	else {
//		imageinputRGB = this->ImageInputRGB(this->maskrect.Trans()).clone();
//		imageinputHSI = this->ImageInputHSI(this->maskrect.Trans()).clone();
//	}
//
//	//
//	this->ImageOutputGrey = cv::Mat(imageinputRGB.size(), CV_8UC1,Scalar(0));
//	//
//	int height = imageinputRGB.rows;
//	int width = imageinputRGB.cols;
//	//
//	for (int r = 0; r < height; r++) {
//		Vec3b* datainputrgb = imageinputRGB.ptr<Vec3b>(r);
//		Vec3b* datainputhsi = imageinputHSI.ptr<Vec3b>(r);
//		//
//		uchar* dataOutput1 = this->ImageOutputGrey.ptr<uchar>(r);
//		for (int c = 0; c < width; c++) {
//			int RValue = datainputrgb[c][2];
//			int GValue = datainputrgb[c][1];
//			int BValue = datainputrgb[c][0];
//			//
//			int HValue = datainputhsi[c][0];
//			int SValue = datainputhsi[c][1];
//			int IValue = datainputhsi[c][2];
//			//
//			for (ccInsColorRange& element :ColorRanges) {
//				if (element.isSelected==0) {
//					continue;
//				}
//				if (element.colorSpace == 0) {
//					//rgb空间
//					if (RValue >= element.planeRangeR_H.nominal + element.planeRangeR_H.lowTolerance &&
//						RValue <= element.planeRangeR_H.nominal + element.planeRangeR_H.highTolerance &&
//						GValue >= element.planeRangeG_S.nominal + element.planeRangeG_S.lowTolerance &&
//						GValue <= element.planeRangeG_S.nominal + element.planeRangeG_S.highTolerance &&
//						BValue >= element.planeRangeB_I.nominal + element.planeRangeB_I.lowTolerance &&
//						BValue <= element.planeRangeB_I.nominal + element.planeRangeB_I.highTolerance) {
//						dataOutput1[c] = 255;
//						break;
//					}
//				}
//				else {
//					//hsi空间
//					if (HValue >= element.planeRangeR_H.nominal + element.planeRangeR_H.lowTolerance &&
//						HValue <= element.planeRangeR_H.nominal + element.planeRangeR_H.highTolerance &&
//						SValue >= element.planeRangeG_S.nominal + element.planeRangeG_S.lowTolerance &&
//						SValue <= element.planeRangeG_S.nominal + element.planeRangeG_S.highTolerance &&
//						IValue >= element.planeRangeB_I.nominal + element.planeRangeB_I.lowTolerance &&
//						IValue <= element.planeRangeB_I.nominal + element.planeRangeB_I.highTolerance) {
//						dataOutput1[c] = 255;
//						break;
//					}
//				}
//			}
//		}
//	}
//	//
//	return true;
//}


#include <omp.h>


bool ColorSegmentTool::Run() {
	start = static_cast<double>(cv::getTickCount());
	//
	int IfRGB = 0;
	int IfHSI = 0;
	//判断是否需要转换hsi图像
	for (ccInsColorRange& element : ColorRanges) {
		if (element.isSelected == 1 && element.colorSpace != 0) {
			IfHSI = 1;
		}
		else if (element.isSelected == 1 && element.colorSpace == 0) {
			IfRGB = 1;
		}
	}
	if (IfHSI == 1 && (this->ImageInputHSI.cols == 0 || this->ImageInputHSI.rows == 0)) {
		TransBGRToHSI(this->ImageInputRGB, this->ImageInputHSI);
	}
	//
	int height = this->ImageInputRGB.rows;
	int width = this->ImageInputRGB.cols;
	//
	if (this->flagMask == 0) {
		this->maskrect.x = 0;
		this->maskrect.y = 0;
		this->maskrect.width = width;
		this->maskrect.height = height;
	}
	//
	this->ImageOutputGrey = cv::Mat(this->maskrect.height, this->maskrect.width, CV_8UC1, cv::Scalar(0));
	//
	int r_start = this->maskrect.y;
	int r_end = this->maskrect.y + this->maskrect.height;
	int c_start = this->maskrect.x;
	int c_end = this->maskrect.x + this->maskrect.width;
	//
	int RValue,GValue,BValue;
	int HValue,SValue,IValue;
	//
	//vector<vector<double>> validcolothreshs;
	//
	omp_set_num_threads(3);
#pragma omp parallel for private(RValue,GValue,BValue, HValue,SValue,IValue) schedule(dynamic)
	for (int r = r_start; r < r_end; r++) {
		cv::Vec3b* datainputrgb = nullptr;
		cv::Vec3b* datainputhsi = nullptr;
		if (IfRGB) {
			datainputrgb = this->ImageInputRGB.ptr<cv::Vec3b>(r);
		}
		if (IfHSI) {
			datainputhsi = this->ImageInputHSI.ptr<cv::Vec3b>(r);
		}
		uchar* dataOutput1 = this->ImageOutputGrey.ptr<uchar>(r-int(this->maskrect.y)) - int(this->maskrect.x);
		//
		for (int c = c_start; c < c_end; c++) {
			//
			if (IfRGB) {
				RValue = datainputrgb[c][2];
				GValue = datainputrgb[c][1];
				BValue = datainputrgb[c][0];
			}
			if (IfHSI) {
				HValue = datainputhsi[c][0];
				SValue = datainputhsi[c][1];
				IValue = datainputhsi[c][2];
			}
			//
			int flagValuechoose = 0;
			for (ccInsColorRange& element : ColorRanges) {
				if (element.isSelected == 0) {
					continue;
				}
				if (element.colorSpace == 0) {
					//rgb空间
					if (RValue >= element.planeRangeR_H.lowthresh &&
						RValue <= element.planeRangeR_H.highthresh &&
						GValue >= element.planeRangeG_S.lowthresh &&
						GValue <= element.planeRangeG_S.highthresh &&
						BValue >= element.planeRangeB_I.lowthresh &&
						BValue <= element.planeRangeB_I.highthresh) {
						dataOutput1[c] = 255;
						flagValuechoose = 1;
					}
				}
				else {
					//hsi空间
					if (HValue >= element.planeRangeR_H.lowthresh &&
						HValue <= element.planeRangeR_H.highthresh &&
						SValue >= element.planeRangeG_S.lowthresh &&
						SValue <= element.planeRangeG_S.highthresh &&
						IValue >= element.planeRangeB_I.lowthresh &&
						IValue <= element.planeRangeB_I.highthresh) {
						dataOutput1[c] = 255;
						flagValuechoose = 1;
					}
				}
				//
				if (flagValuechoose==1) {
					break;
				}
			}
		}
	}
	//
	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	return true;
}






bool ColorSegmentTool::CountImageOutputColor(cv::Vec3b OverlayColor, cv::Mat& ImageOutputColor) {
	start = static_cast<double>(cv::getTickCount());

	if (this->flagMask ==0) {
		this->maskrect.x = 0;
		this->maskrect.y = 0;
		this->maskrect.width = this->ImageInputRGB.cols;
		this->maskrect.height = this->ImageInputRGB.rows;
	}
	if (this->ImageOutputGrey.cols == this->maskrect.width && this->ImageOutputGrey.rows == this->maskrect.height) {
		ImageOutputColor = this->ImageInputRGB.clone();
		//ImageOutputColor = this->ImageInputRGB;
		//
		time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());
		//
		int height = this->ImageOutputGrey.rows;
		int width = this->ImageOutputGrey.cols;
		int step = ImageOutputColor.step;
		//
		int R = OverlayColor[0];
		int G = OverlayColor[1];
		int B = OverlayColor[2];
		float inv;
		for (int i = 0; i < 256; i++) {
			inv = this->datagrayvalmap[i];
			this->Rdatagrayvalmap[i] = inv * R;
			this->Gdatagrayvalmap[i] = inv * G;
			this->Bdatagrayvalmap[i] = inv * B;
		}

		time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());
		//
		int grayval;
		uchar* colorgrayval;
		for (int r = 0; r < height; r++) {
			uchar* datagrey = this->ImageOutputGrey.ptr<uchar>(r);
			uchar* datacolor = ImageOutputColor.data + (r + this->offsetMaskCut_y)*step + this->offsetMaskCut_x * 3;
			colorgrayval = datacolor;
			for (int c = 0; c < width; c++) {
				grayval = datagrey[c];
				//
				colorgrayval[0] = min(255, max(0, (int)(colorgrayval[0] + Bdatagrayvalmap[grayval])));
				colorgrayval[1] = min(255, max(0, (int)(colorgrayval[1] + Gdatagrayvalmap[grayval])));
				colorgrayval[2] = min(255, max(0, (int)(colorgrayval[2] + Rdatagrayvalmap[grayval])));
				//
				colorgrayval += 3;
			}
		}
		//
		time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		return true;
	}
	//
	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	return false;
}







//double fast_acos(double x) {
//	if (x < -1.0) {
//		x = -1.0;
//	}
//	if (x > 1.0) {
//		x = 1.0;
//	}
//
//	// 在 x 处使用切比雪夫多项式逼近 acos(x)
//	double c1 = 1.5707288;
//	double c2 = -0.2121144;
//	double c3 = 0.0742610;
//	double c4 = -0.0187293;
//
//	double sqrt_part = std::sqrt(1.0 - x);
//
//	double acos_approx = ((c4 * x + c3) * x + c2) * x + c1;
//	acos_approx *= sqrt_part;
//
//	return acos_approx;
//}


float fast_acos(float x) {
	if (x < -1.0) {
		x = -1.0;
	}
	if (x > 1.0) {
		x = 1.0;
	}

	// 在 x 处使用切比雪夫多项式逼近 acos(x)
	float c1 = 1.571;
	float c2 = -0.212;
	float c3 = 0.0743;
	float c4 = -0.0187;

	float sqrt_part = std::sqrt(1.0 - x);

	float acos_approx = ((c4 * x + c3) * x + c2) * x + c1;
	acos_approx *= sqrt_part;

	return acos_approx;
}



void ColorSegmentTool::TransBGRToHSI(cv::Mat& ImageInputRGB, cv::Mat& ImageInputHSI) {
	start = static_cast<double>(cv::getTickCount());


	if (ImageInputRGB.channels() != 3) {
		ImageInputHSI = cv::Mat::zeros(0, 0, ImageInputRGB.type());
		return;
	}
	//
	int height = ImageInputRGB.rows;
	int width = ImageInputRGB.cols;
	//
	ImageInputHSI = cv::Mat(ImageInputRGB.size(), ImageInputRGB.type());
	float r, g, b, H, S, I, den, theta, sum, min_RGB;


	omp_set_num_threads(4);
    #pragma omp parallel for private(r, g, b, H, S, I, den, theta, sum, min_RGB) schedule(dynamic)
	for (int i = 0; i < height; i++) {
		cv::Vec3b* ImageImageInputRGBdata = ImageInputRGB.ptr<cv::Vec3b>(i);
		cv::Vec3b* ImageInputHSIdata = ImageInputHSI.ptr<cv::Vec3b>(i);
		for (int j = 0; j < width; j++) {
			b = 1.0* ImageImageInputRGBdata[j][0] / 255.0;
			g = 1.0* ImageImageInputRGBdata[j][1] / 255.0;
			r = 1.0* ImageImageInputRGBdata[j][2] / 255.0;

		
			/////////////////////H
			den = (r - g)*(r - g) + (r - b)*(g - b);
			if (abs(den)<1e-6) {
				H = 0; // 分母不能为0
			}
			else {
				theta = fast_acos(0.5 * ((r - g) + (r - b)) / sqrt(den));
				if (b <= g) {
					H = theta/ twoPI;
				}
				else {
					H = 1- theta / twoPI;
				}
			}
			/////////////////////S
			sum = b + g + r;
			if (sum == 0) {
				S = 0;
			}
			else {
				min_RGB = min(min(b, g), r); // min(R,G,B)
				S = 1 - 3.0 * min_RGB / sum;
			}
			/////////////////////I
			I = sum / 3.0;

			// 将S分量和H分量都扩充到[0,255]区间以便于显示;一般H分量在[0,2pi]之间，S在[0,1]之间
			ImageInputHSIdata[j][0] = (H * 255.0);     //ceil
			ImageInputHSIdata[j][1] = (S * 255.0);
			ImageInputHSIdata[j][2] = (I * 255.0);
		}
	}

	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	return;
}



bool ColorSegmentTool::GetMeanColorFromImageRegion(ccInsRectangle region, int Space, double& R_H, double& G_S, double& B_I,
	int* histogram256_plane_R_H, double* histogram256_log_plane_R_H,
	int* histogram256_plane_G_S, double* histogram256_log_plane_G_S,
	int* histogram256_plane_B_I, double* histogram256_log_plane_B_I) {
	//
	//if (this->ImageInputHSI.cols == 0 || this->ImageInputHSI.rows == 0) {
	//	if (Space != 0) {
	//		TransBGRToHSI(this->ImageInputRGB, this->ImageInputHSI);
	//	}
	//}


	B_I = 0;
	G_S = 0;
	R_H = 0;
	//
	if (Space == 0) {
		int height = ImageInputRGB.rows;
		int width = ImageInputRGB.cols;
		//
		int rStart = max(0, (int)round(region.Y));
		int rEnd = min(height - 1, (int)round(region.Y + region.Height));
		int cStart = max(0, (int)round(region.X));
		int cEnd = min(width - 1, (int)round(region.X + region.Width));
		//
		double RMean = 0.0;
		double GMean = 0.0;
		double BMean = 0.0;
		int elementnums = 0;
		//
		for (int r = rStart; r <= rEnd; r++) {
			cv::Vec3b* data = ImageInputRGB.ptr<cv::Vec3b>(r);
			for (int c = cStart; c <= cEnd; c++) {
				elementnums++;
				BMean += data[c][0];
				GMean += data[c][1];
				RMean += data[c][2];
				//
				histogram256_plane_B_I[data[c][0]]++;
				histogram256_plane_G_S[data[c][1]]++;
				histogram256_plane_R_H[data[c][2]]++;
			}
		}
		if (elementnums < 1) {
			return false;
		}
		else {
			B_I = BMean / elementnums;
			G_S = GMean / elementnums;
			R_H = RMean / elementnums;
			//
			for (int i = 0; i < 256; i++) {
				histogram256_log_plane_B_I[i] = log(1 + histogram256_plane_B_I[i]);
				histogram256_log_plane_G_S[i] = log(1 + histogram256_plane_G_S[i]);
				histogram256_log_plane_R_H[i] = log(1 + histogram256_plane_R_H[i]);
			}

		}
	}
	else {
		if (this->ImageInputHSI.cols != ImageInputRGB.cols || this->ImageInputHSI.rows != ImageInputRGB.rows) {
			//【没有已算好的HSI图】
			float r, g, b, H, S, I, den, theta, sum, min_RGB;
			uchar H_, S_, I_;
			//
			int height = ImageInputRGB.rows;
			int width = ImageInputRGB.cols;
			//
			int rStart = max(0, (int)round(region.Y));
			int rEnd = min(height - 1, (int)round(region.Y + region.Height));
			int cStart = max(0, (int)round(region.X));
			int cEnd = min(width - 1, (int)round(region.X + region.Width));
			//
			double HMean = 0.0;
			double SMean = 0.0;
			double IMean = 0.0;
			int elementnums = 0;
			//
			for (int i = rStart; i <= rEnd; i++) {
				cv::Vec3b* data = ImageInputRGB.ptr<cv::Vec3b>(i);
				for (int j = cStart; j <= cEnd; j++) {
					elementnums++;
					//【计算H、S、I值】
					b = 1.0* data[j][0] / 255.0;
					g = 1.0* data[j][1] / 255.0;
					r = 1.0* data[j][2] / 255.0;
					/////////////////////H
					den = (r - g)*(r - g) + (r - b)*(g - b);
					if (abs(den) < 1e-6) {
						H = 0; // 分母不能为0
					}
					else {
						theta = fast_acos(0.5 * ((r - g) + (r- b)) / sqrt(den));
						if (b <= g) {
							H = theta / twoPI;
						}
						else {
							H = 1 - theta / twoPI;
						}
					}
					/////////////////////S
					sum = b + g+ r;
					if (sum == 0) {
						S = 0;
					}
					else {
						min_RGB = min(min(b, g), r); // min(R,G,B)
						S = 1 - 3.0 * min_RGB / sum;
					}

					/////////////////////I
					I = sum / 3.0;
					/////////////////////
					H_ = H * 255.0;
					S_ = S * 255.0;
					I_ = I * 255.0;

					//
					HMean += H_;
					SMean += S_;
					IMean += I_;
					//
					histogram256_plane_R_H[H_]++;
					histogram256_plane_G_S[S_]++;
					histogram256_plane_B_I[I_]++;
				}
			}
			if (elementnums < 1) {
				return false;
			}
			else {
				B_I = IMean / elementnums;
				G_S = SMean / elementnums;
				R_H = HMean / elementnums;
				//
				for (int i = 0; i < 256; i++) {
					histogram256_log_plane_B_I[i] = log(1 + histogram256_plane_B_I[i]);
					histogram256_log_plane_G_S[i] = log(1 + histogram256_plane_G_S[i]);
					histogram256_log_plane_R_H[i] = log(1 + histogram256_plane_R_H[i]);
				}
			}
		}
		else {
			//
			int height = ImageInputHSI.rows;
			int width = ImageInputHSI.cols;
			//
			int rStart = max(0, (int)round(region.Y));
			int rEnd = min(height - 1, (int)round(region.Y + region.Height));
			int cStart = max(0, (int)round(region.X));
			int cEnd = min(width - 1, (int)round(region.X + region.Width));
			//
			double HMean = 0.0;
			double SMean = 0.0;
			double IMean = 0.0;
			int elementnums = 0;
			//
			for (int r = rStart; r <= rEnd; r++) {
				cv::Vec3b* data = ImageInputHSI.ptr<cv::Vec3b>(r);
				for (int c = cStart; c <= cEnd; c++) {
					elementnums++;
					//
					HMean += data[c][0];
					SMean += data[c][1];
					IMean += data[c][2];
					//
					histogram256_plane_R_H[data[c][0]]++;
					histogram256_plane_G_S[data[c][1]]++;
					histogram256_plane_B_I[data[c][2]]++;
				}
			}
			if (elementnums < 1) {
				return false;
			}
			else {
				B_I = IMean / elementnums;
				G_S = SMean / elementnums;
				R_H = HMean / elementnums;
				//
				for (int i = 0; i < 256; i++) {
					histogram256_log_plane_B_I[i] = log(1 + histogram256_plane_B_I[i]);
					histogram256_log_plane_G_S[i] = log(1 + histogram256_plane_G_S[i]);
					histogram256_log_plane_R_H[i] = log(1 + histogram256_plane_R_H[i]);
				}
			}
		}
	}

	//
	return true;
}



bool ColorSegmentTool::GetMeanColorFromImageRegion(ccInsRectangle region, int Space, double& R_H, double& G_S, double& B_I) {
	//
	//if (this->ImageInputHSI.cols == 0 || this->ImageInputHSI.rows == 0) {
	//	if (Space != 0) {
	//		TransBGRToHSI(this->ImageInputRGB, this->ImageInputHSI);
	//	}
	//}


	B_I = 0;
	G_S = 0;
	R_H = 0;
	//
	if (Space == 0) {
		int height = ImageInputRGB.rows;
		int width = ImageInputRGB.cols;
		//
		int rStart = max(0, (int)round(region.Y));
		int rEnd = min(height - 1, (int)round(region.Y + region.Height));
		int cStart = max(0, (int)round(region.X));
		int cEnd = min(width - 1, (int)round(region.X + region.Width));
		//
		double RMean = 0.0;
		double GMean = 0.0;
		double BMean = 0.0;
		int elementnums = 0;
		//
		for (int r = rStart; r <= rEnd; r++) {
			cv::Vec3b* data = ImageInputRGB.ptr<cv::Vec3b>(r);
			for (int c = cStart; c <= cEnd; c++) {
				elementnums++;
				BMean += data[c][0];
				GMean += data[c][1];
				RMean += data[c][2];
			}
		}
		if (elementnums < 1) {
			return false;
		}
		else {
			B_I = BMean / elementnums;
			G_S = GMean / elementnums;
			R_H = RMean / elementnums;

		}
	}
	else {
		if (this->ImageInputHSI.cols != ImageInputRGB.cols || this->ImageInputHSI.rows != ImageInputRGB.rows) {
			//【没有已算好的HSI图】
			float r, g, b, H, S, I, den, theta, sum, min_RGB;
			uchar H_, S_, I_;
			//
			int height = ImageInputRGB.rows;
			int width = ImageInputRGB.cols;
			//
			int rStart = max(0, (int)round(region.Y));
			int rEnd = min(height - 1, (int)round(region.Y + region.Height));
			int cStart = max(0, (int)round(region.X));
			int cEnd = min(width - 1, (int)round(region.X + region.Width));
			//
			double HMean = 0.0;
			double SMean = 0.0;
			double IMean = 0.0;
			int elementnums = 0;
			//
			for (int i = rStart; i <= rEnd; i++) {
				cv::Vec3b* data = ImageInputRGB.ptr<cv::Vec3b>(i);
				for (int j = cStart; j <= cEnd; j++) {
					elementnums++;
					//【计算H、S、I值】
					b = 1.0* data[j][0] / 255.0;
					g = 1.0* data[j][1] / 255.0;
					r = 1.0* data[j][2] / 255.0;
					/////////////////////H
					den = (r - g)*(r - g) + (r - b)*(g - b);
					if (abs(den) < 1e-6) {
						H = 0; // 分母不能为0
					}
					else {
						theta = fast_acos(0.5 * ((r - g) + (r - b)) / sqrt(den));
						if (b <= g) {
							H = theta / twoPI;
						}
						else {
							H = 1 - theta / twoPI;
						}
					}
					/////////////////////S
					sum = b + g + r;
					if (sum == 0) {
						S = 0;
					}
					else {
						min_RGB = min(min(b, g), r); // min(R,G,B)
						S = 1 - 3.0 * min_RGB / sum;
					}

					/////////////////////I
					I = sum / 3.0;
					/////////////////////
					H_ = H * 255.0;
					S_ = S * 255.0;
					I_ = I * 255.0;

					//
					HMean += H_;
					SMean += S_;
					IMean += I_;
				}
			}
			if (elementnums < 1) {
				return false;
			}
			else {
				B_I = IMean / elementnums;
				G_S = SMean / elementnums;
				R_H = HMean / elementnums;
			}
		}
		else {
			//
			int height = ImageInputHSI.rows;
			int width = ImageInputHSI.cols;
			//
			int rStart = max(0, (int)round(region.Y));
			int rEnd = min(height - 1, (int)round(region.Y + region.Height));
			int cStart = max(0, (int)round(region.X));
			int cEnd = min(width - 1, (int)round(region.X + region.Width));
			//
			double HMean = 0.0;
			double SMean = 0.0;
			double IMean = 0.0;
			int elementnums = 0;
			//
			for (int r = rStart; r <= rEnd; r++) {
				cv::Vec3b* data = ImageInputHSI.ptr<cv::Vec3b>(r);
				for (int c = cStart; c <= cEnd; c++) {
					elementnums++;
					//
					HMean += data[c][0];
					SMean += data[c][1];
					IMean += data[c][2];
				}
			}
			if (elementnums < 1) {
				return false;
			}
			else {
				B_I = IMean / elementnums;
				G_S = SMean / elementnums;
				R_H = HMean / elementnums;
			}
		}
	}

	//
	return true;
}
