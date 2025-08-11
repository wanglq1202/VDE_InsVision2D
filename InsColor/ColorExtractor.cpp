#include"pch.h"
#include"ColorExtractor.h"

void ColorExtractorTool::Setparams(ParamNamesColorExtractor params) {
	this-> Softness = params.Softness_ColorExtractor;
	this->IfCountPixelsnum_Result = params.IfCountPixelsnum_Result_ColorExtractor;
	this->IfCountGrayImage_Result = params.IfCountGrayImage_Result_ColorExtractor;
	this->IfCountColorImage_Result = params.IfCountColorImage_Result_ColorExtractor;
	this->IfCountPixelsnum_GroupResults = params.IfCountPixelsnum_GroupResults_ColorExtractor;
	this->IfCountGrayImage_GroupResults = params.IfCountGrayImage_GroupResults_ColorExtractor;
	this->IfCountColorImage_GroupResults = params.IfCountColorImage_GroupResults_ColorExtractor;
	//
	cv::Mat inputImageMask = cv::Mat(params.inputImageMask_ColorExtractor.height, params.inputImageMask_ColorExtractor.width, CV_8UC1, params.inputImageMask_ColorExtractor.data, params.inputImageMask_ColorExtractor.stride);
	this->inputImageMaskOffsetX = params.inputImageMaskOffsetX_ColorExtractor;
	this->inputImageMaskOffsetY = params.inputImageMaskOffsetY_ColorExtractor;
	//
	return; 
}

bool ColorExtractorTool::SetInputImage(ccInsImage& Image) {
	if (Image.height > 0 && Image.width > 0 && Image.channels == 3) {
		this->ImageInputRGB = cv::Mat(Image.height, Image.width, CV_8UC3, Image.data, Image.stride);
		return true;
	}
	return false;
}


#include <omp.h>


//////////【可用版本】
//
//bool ColorExtractorTool::Run() {
//	start = static_cast<double>(cv::getTickCount());
//
//
//	//【1】
//	ImageOutputGrey_groups.clear();
//	//
//	int height = this->ImageInputRGB.rows;
//	int width = this->ImageInputRGB.cols;
//	//
//	if (this->flagMask == 0) {
//		this->maskrect.x = 0;
//		this->maskrect.y = 0;
//		this->maskrect.width = width;
//		this->maskrect.height = height;
//		this->ImageMaskCut = cv::Mat(height,width,CV_8UC1, cv::Scalar(1));
//	}
//	//
//	this->ImageOutputGrey = cv::Mat(this->maskrect.height, this->maskrect.width, CV_8UC1, cv::Scalar(0));
//	//
//	int r_start = this->maskrect.y;
//	int r_end = this->maskrect.y + this->maskrect.height;
//	int c_start = this->maskrect.x;
//	int c_end = this->maskrect.x + this->maskrect.width;
//	//
//	int RValue, GValue, BValue;
//
//
//	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//	//【2】
//	for (InsColorExtractorGroup& group : this->ColorGroups) {
//		if (group.Enabled == 0) {
//			continue;
//		}
//		//生成当前group的结果图
//		cv::Mat result_tempgroup = cv::Mat(this->maskrect.height, this->maskrect.width, CV_8UC1, cv::Scalar(0));
//		if (group.IfInOrder==0) {
//			//[1]处理group中属性为add的element
//			for (InsColorExtractorElement& element : group.ColorExtractorElements) {
//				if (element.CombineMethod == 1 || element.Enabled==0) {
//					continue;
//				}
//				//
//				int elementcolorssize = element.colors.size();
//				//
//				vector<int> Rlow(elementcolorssize);   //element.colors.size()
//				vector<int> Rhigh(elementcolorssize);
//				vector<int> Glow(elementcolorssize);
//				vector<int> Ghigh(elementcolorssize);
//				vector<int> Blow(elementcolorssize);
//				vector<int> Bhigh(elementcolorssize);
//				for (int indexrgb = 0; indexrgb < elementcolorssize; indexrgb++) {
//					ccInsColorRGB rgb = element.colors[indexrgb];
//					//
//					Rlow[indexrgb] = rgb.R*element.MatteLineLimitLow;
//					Rhigh[indexrgb] = rgb.R*element.MatteLineLimitHigh;
//					Glow[indexrgb] = rgb.G*element.MatteLineLimitLow;
//					Ghigh[indexrgb] = rgb.G*element.MatteLineLimitHigh;
//					Blow[indexrgb] = rgb.B*element.MatteLineLimitLow;
//					Bhigh[indexrgb] = rgb.B*element.MatteLineLimitHigh;
//				}
//				//
//#pragma omp parallel for private(RValue,GValue,BValue)
//				for (int r = r_start; r < r_end; r++) {
//					uchar* dataimagemask = this->ImageMaskCut.ptr<uchar>(r - int(this->maskrect.y));
//					cv::Vec3b* datainputrgb = this->ImageInputRGB.ptr<cv::Vec3b>(r);
//					uchar* dataOutput1 = this->ImageOutputGrey.ptr<uchar>(r - int(this->maskrect.y));
//					//
//					for (int c = c_start; c < c_end; c++) {
//						if (dataimagemask[c - int(this->maskrect.x)] == 0) {
//							continue;
//						}
//						//
//						RValue = datainputrgb[c][2];
//						GValue = datainputrgb[c][1];
//						BValue = datainputrgb[c][0];
//						//
//						int indexrgb = 0;
//						for (int indexrgb = 0; indexrgb < elementcolorssize;indexrgb++) {
//							if (RValue >= Rlow[indexrgb] && RValue <= Rhigh[indexrgb] &&
//								GValue >= Glow[indexrgb] && GValue <= Ghigh[indexrgb] &&
//								BValue >= Blow[indexrgb] && BValue <= Bhigh[indexrgb]) {
//								result_tempgroup.at<uchar>(r - int(this->maskrect.y), c - int(this->maskrect.x)) = 255;
//								break;
//							}
//						}
//					}
//				}
//			}
//			//[2]处理group中属性为subtract的element
//			for (InsColorExtractorElement& element : group.ColorExtractorElements) {
//				if (element.CombineMethod == 0 || element.Enabled == 0) {
//					continue;
//				}
//				//
//				int elementcolorssize = element.colors.size();
//				//
//				vector<int> Rlow(elementcolorssize);   //element.colors.size()
//				vector<int> Rhigh(elementcolorssize);
//				vector<int> Glow(elementcolorssize);
//				vector<int> Ghigh(elementcolorssize);
//				vector<int> Blow(elementcolorssize);
//				vector<int> Bhigh(elementcolorssize);
//				for (int indexrgb = 0; indexrgb < elementcolorssize; indexrgb++) {
//					ccInsColorRGB rgb = element.colors[indexrgb];
//					//
//					Rlow[indexrgb] = rgb.R*element.MatteLineLimitLow;
//					Rhigh[indexrgb] = rgb.R*element.MatteLineLimitHigh;
//					Glow[indexrgb] = rgb.G*element.MatteLineLimitLow;
//					Ghigh[indexrgb] = rgb.G*element.MatteLineLimitHigh;
//					Blow[indexrgb] = rgb.B*element.MatteLineLimitLow;
//					Bhigh[indexrgb] = rgb.B*element.MatteLineLimitHigh;
//				}
//			//
//#pragma omp parallel for private(RValue,GValue,BValue)
//				for (int r = r_start; r < r_end; r++) {
//					uchar* dataimagemask = this->ImageMaskCut.ptr<uchar>(r - int(this->maskrect.y));
//					cv::Vec3b* datainputrgb = this->ImageInputRGB.ptr<cv::Vec3b>(r);
//					uchar* dataOutput1 = this->ImageOutputGrey.ptr<uchar>(r - int(this->maskrect.y));
//					//
//					for (int c = c_start; c < c_end; c++) {
//						if (dataimagemask[c - int(this->maskrect.x)] == 0) {
//							continue;
//						}
//						//
//						RValue = datainputrgb[c][2];
//						GValue = datainputrgb[c][1];
//						BValue = datainputrgb[c][0];
//						//
//						for (int indexrgb = 0; indexrgb < elementcolorssize; indexrgb++) {
//							if (RValue >= Rlow[indexrgb] && RValue <= Rhigh[indexrgb] &&
//								GValue >= Glow[indexrgb] && GValue <= Ghigh[indexrgb] &&
//								BValue >= Blow[indexrgb] && BValue <= Bhigh[indexrgb]) {
//								result_tempgroup.at<uchar>(r - int(this->maskrect.y), c - int(this->maskrect.x)) = 0;
//								break;
//							}
//						}
//					}
//				}
//			}
//		}
//		else {
//			for (InsColorExtractorElement& element : group.ColorExtractorElements) {
//				if (element.CombineMethod == 0 || element.Enabled == 0) {
//					//
//					int elementcolorssize = element.colors.size();
//					//
//					vector<int> Rlow(elementcolorssize);   //element.colors.size()
//					vector<int> Rhigh(elementcolorssize);
//					vector<int> Glow(elementcolorssize);
//					vector<int> Ghigh(elementcolorssize);
//					vector<int> Blow(elementcolorssize);
//					vector<int> Bhigh(elementcolorssize);
//					for (int indexrgb = 0; indexrgb < elementcolorssize; indexrgb++) {
//						ccInsColorRGB rgb = element.colors[indexrgb];
//						//
//						Rlow[indexrgb] = rgb.R*element.MatteLineLimitLow;
//						Rhigh[indexrgb] = rgb.R*element.MatteLineLimitHigh;
//						Glow[indexrgb] = rgb.G*element.MatteLineLimitLow;
//						Ghigh[indexrgb] = rgb.G*element.MatteLineLimitHigh;
//						Blow[indexrgb] = rgb.B*element.MatteLineLimitLow;
//						Bhigh[indexrgb] = rgb.B*element.MatteLineLimitHigh;
//					}
//					//
//#pragma omp parallel for private(RValue,GValue,BValue)
//					for (int r = r_start; r < r_end; r++) {
//						uchar* dataimagemask = this->ImageMaskCut.ptr<uchar>(r - int(this->maskrect.y));
//						cv::Vec3b* datainputrgb = this->ImageInputRGB.ptr<cv::Vec3b>(r);
//						uchar* dataOutput1 = this->ImageOutputGrey.ptr<uchar>(r - int(this->maskrect.y));
//						//
//						for (int c = c_start; c < c_end; c++) {
//							if (dataimagemask[c - int(this->maskrect.x)] == 0) {
//								continue;
//							}
//							//
//							RValue = datainputrgb[c][2];
//							GValue = datainputrgb[c][1];
//							BValue = datainputrgb[c][0];
//							//
//							for (int indexrgb = 0; indexrgb < elementcolorssize; indexrgb++) {
//								if (RValue >= Rlow[indexrgb] && RValue <= Rhigh[indexrgb] &&
//									GValue >= Glow[indexrgb] && GValue <= Ghigh[indexrgb] &&
//									BValue >= Blow[indexrgb] && BValue <= Bhigh[indexrgb]) {
//									result_tempgroup.at<uchar>(r - int(this->maskrect.y), c - int(this->maskrect.x)) = 255;
//									break;
//								}
//							}
//						}
//					}
//				}
//				else {
//					int elementcolorssize = element.colors.size();
//					//
//					vector<int> Rlow(elementcolorssize);   //element.colors.size()
//					vector<int> Rhigh(elementcolorssize);
//					vector<int> Glow(elementcolorssize);
//					vector<int> Ghigh(elementcolorssize);
//					vector<int> Blow(elementcolorssize);
//					vector<int> Bhigh(elementcolorssize);
//					for (int indexrgb = 0; indexrgb < elementcolorssize; indexrgb++) {
//						ccInsColorRGB rgb = element.colors[indexrgb];
//						//
//						Rlow[indexrgb] = rgb.R*element.MatteLineLimitLow;
//						Rhigh[indexrgb] = rgb.R*element.MatteLineLimitHigh;
//						Glow[indexrgb] = rgb.G*element.MatteLineLimitLow;
//						Ghigh[indexrgb] = rgb.G*element.MatteLineLimitHigh;
//						Blow[indexrgb] = rgb.B*element.MatteLineLimitLow;
//						Bhigh[indexrgb] = rgb.B*element.MatteLineLimitHigh;
//					}
//					//
//#pragma omp parallel for private(RValue,GValue,BValue)
//					for (int r = r_start; r < r_end; r++) {
//						uchar* dataimagemask = this->ImageMaskCut.ptr<uchar>(r - int(this->maskrect.y));
//						cv::Vec3b* datainputrgb = this->ImageInputRGB.ptr<cv::Vec3b>(r);
//						uchar* dataOutput1 = this->ImageOutputGrey.ptr<uchar>(r - int(this->maskrect.y));
//						//
//						for (int c = c_start; c < c_end; c++) {
//							if (dataimagemask[c - int(this->maskrect.x)] == 0) {
//								continue;
//							}
//							//
//							RValue = datainputrgb[c][2];
//							GValue = datainputrgb[c][1];
//							BValue = datainputrgb[c][0];
//							//
//							int indexrgb = 0;
//							for (int indexrgb = 0; indexrgb < elementcolorssize; indexrgb++) {
//								if (RValue >= Rlow[indexrgb] && RValue <= Rhigh[indexrgb] &&
//									GValue >= Glow[indexrgb] && GValue <= Ghigh[indexrgb] &&
//									BValue >= Blow[indexrgb] && BValue <= Bhigh[indexrgb]) {
//									result_tempgroup.at<uchar>(r - int(this->maskrect.y), c - int(this->maskrect.x)) = 0;
//									break;
//								}
//							}
//						}
//					}
//				}
//			}
//		}
//
//		//[3]
//		ImageOutputGrey_groups.push_back(result_tempgroup);
//		this->ImageOutputGrey += result_tempgroup;
//	}
//	//
//
//
//
//
//	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//	//【3】
//	this->ImageOutputColor_groups.clear();
//	this->PixelsOutput_groups.clear();
//	//
//	if (this->IfCountColorImage_Result) {
//		this->ImageOutputColor = CountImageOutputColor(this->ImageOutputGrey);
//	}
//	if (this->IfCountPixelsnum_Result) {
//		PixelsOutput = 0;
//		for (int r = 0; r < this->ImageOutputGrey.rows;r++) {
//			uchar* data = this->ImageOutputGrey.ptr<uchar>(r);
//			for (int c = 0; c < this->ImageOutputGrey.cols; c++) {
//				if (data[c]!=0) {
//					PixelsOutput++;
//				}
//			}
//		}
//	}
//	//
//	if (this->IfCountColorImage_GroupResults) {
//		for (int i = 0; i < this->ImageOutputGrey_groups.size();i++) {
//			cv::Mat temp = CountImageOutputColor(this->ImageOutputGrey_groups[i]);
//			this->ImageOutputColor_groups.push_back(temp);
//		}
//	}
//	if (this->IfCountPixelsnum_GroupResults) {
//		for (int i = 0; i < this->ImageOutputGrey_groups.size(); i++) {
//			int PixelsOutputtemp = 0;
//			for (int r = 0; r < this->ImageOutputGrey_groups[i].rows; r++) {
//				uchar* data = this->ImageOutputGrey_groups[i].ptr<uchar>(r);
//				for (int c = 0; c < this->ImageOutputGrey_groups[i].cols; c++) {
//					if (data[c] != 0) {
//						PixelsOutputtemp++;
//					}
//				}
//			}
//			this->PixelsOutput_groups.push_back(PixelsOutputtemp);
//		}
//	}
//
//
//
//
//
//
//	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//	return true;
//}



////////【可用版本】

bool ColorExtractorTool::Run() {
	start = static_cast<double>(cv::getTickCount());


	//【1】
	ImageOutputGrey_groups.clear();
	//
	int height = this->ImageInputRGB.rows;
	int width = this->ImageInputRGB.cols;
	//
	if (this->flagMask == 0) {
		this->maskrect.x = 0;
		this->maskrect.y = 0;
		this->maskrect.width = width;
		this->maskrect.height = height;
		this->ImageMaskCut = cv::Mat(height, width, CV_8UC1, cv::Scalar(1));
	}
	//
	this->ImageOutputGrey = cv::Mat(this->maskrect.height, this->maskrect.width, CV_8UC1, cv::Scalar(0));
	//
	int r_start = this->maskrect.y;
	int r_end = this->maskrect.y + this->maskrect.height;
	int c_start = this->maskrect.x;
	int c_end = this->maskrect.x + this->maskrect.width;
	//
	int RValue, GValue, BValue;



	//【2】
	for (InsColorExtractorGroup& group : this->ColorGroups) {
		if (group.Enabled == 0) {
			continue;
		}
		//【2-1】整理当前group
		vector <vector<cv::Vec8i>> ColorRanges;
		//
		if (group.IfInOrder == 0) {
			//[1]
			vector<cv::Vec8i> colorrangesadd;
			vector<cv::Vec8i> colorrangessubstract;
			//
			for (InsColorExtractorElement& element : group.ColorExtractorElements) {
				if (element.Enabled == 0) {
					continue;
				}
				//
				if (element.CombineMethod == 0) {
					int elementcolorssize = element.colors.size();
					for (int indexrgb = 0; indexrgb < elementcolorssize; indexrgb++) {
						ccInsColorRGB rgb = element.colors[indexrgb];
						//
						colorrangesadd.push_back({ (int)round(rgb.R*element.MatteLineLimitLow),
												(int)round(rgb.R*element.MatteLineLimitHigh) ,
												(int)round(rgb.G*element.MatteLineLimitLow),
												(int)round(rgb.G*element.MatteLineLimitHigh),
												(int)round(rgb.B*element.MatteLineLimitLow),
												(int)round(rgb.B*element.MatteLineLimitHigh),
												255 });
					}
				}
				else {
					int elementcolorssize = element.colors.size();
					for (int indexrgb = 0; indexrgb < elementcolorssize; indexrgb++) {
						ccInsColorRGB rgb = element.colors[indexrgb];
						//
						colorrangessubstract.push_back({ (int)round(rgb.R*element.MatteLineLimitLow),
												(int)round(rgb.R*element.MatteLineLimitHigh) ,
												(int)round(rgb.G*element.MatteLineLimitLow),
												(int)round(rgb.G*element.MatteLineLimitHigh),
												(int)round(rgb.B*element.MatteLineLimitLow),
												(int)round(rgb.B*element.MatteLineLimitHigh),
												0 });
					}
				}
				
			}
			//
			if (colorrangesadd.size()>0) {
				ColorRanges.push_back(colorrangesadd);
			}
			if (colorrangessubstract.size() > 0) {
				ColorRanges.push_back(colorrangessubstract);
			}
		}
		else {
			for (InsColorExtractorElement& element : group.ColorExtractorElements) {
				if (element.Enabled == 0) {
					continue;
				}
				vector<cv::Vec8i> colorrange;
				//
				if (element.CombineMethod == 0) {
					int elementcolorssize = element.colors.size();
					for (int indexrgb = 0; indexrgb < elementcolorssize; indexrgb++) {
						ccInsColorRGB rgb = element.colors[indexrgb];
						//
						colorrange.push_back({ (int)round(rgb.R*element.MatteLineLimitLow),
												(int)round(rgb.R*element.MatteLineLimitHigh) ,
												(int)round(rgb.G*element.MatteLineLimitLow),
												(int)round(rgb.G*element.MatteLineLimitHigh),
												(int)round(rgb.B*element.MatteLineLimitLow),
												(int)round(rgb.B*element.MatteLineLimitHigh),
												255 });
					}
				}
				else {
					int elementcolorssize = element.colors.size();
					for (int indexrgb = 0; indexrgb < elementcolorssize; indexrgb++) {
						ccInsColorRGB rgb = element.colors[indexrgb];
						//
						colorrange.push_back({ (int)round(rgb.R*element.MatteLineLimitLow),
												(int)round(rgb.R*element.MatteLineLimitHigh) ,
												(int)round(rgb.G*element.MatteLineLimitLow),
												(int)round(rgb.G*element.MatteLineLimitHigh),
												(int)round(rgb.B*element.MatteLineLimitLow),
												(int)round(rgb.B*element.MatteLineLimitHigh),
												0 });
					}
				}
				//
				if (colorrange.size() > 0) {
					if (ColorRanges.size() == 0 || abs(colorrange.back()[6] - ColorRanges.back().back()[6]) > 1) {
						//添加新的
						ColorRanges.push_back(colorrange);
					}
					else {
						ColorRanges.back().insert(ColorRanges.back().end(), colorrange.begin(), colorrange.end());
					}
				}
			}
		}


		time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());


		//【2-2】生成当前group的结果图
		int colorrangessize = ColorRanges.size();
		//
		cv::Mat result_tempgroup = cv::Mat(this->maskrect.height, this->maskrect.width, CV_8UC1, cv::Scalar(0));
		//
omp_set_num_threads(4);
#pragma omp parallel for private(RValue,GValue,BValue)
		for (int r = r_start; r < r_end; r++) {
			uchar* dataimagemask = this->ImageMaskCut.ptr<uchar>(r - int(this->maskrect.y));
			cv::Vec3b* datainputrgb = this->ImageInputRGB.ptr<cv::Vec3b>(r);
			uchar* dataOutput1 = this->ImageOutputGrey.ptr<uchar>(r - int(this->maskrect.y));
			//
			for (int c = c_start; c < c_end; c++) {
				if (dataimagemask[c - int(this->maskrect.x)] == 0) {
					continue;
				}
				//
				RValue = datainputrgb[c][2];
				GValue = datainputrgb[c][1];
				BValue = datainputrgb[c][0];
				//
				for (int indexrange = 0; indexrange < colorrangessize; indexrange++) {
					vector<cv::Vec8i>& colorrange = ColorRanges[indexrange];
					int indexrgbsize = colorrange.size();
					//
					for (int indexrgb = 0; indexrgb < indexrgbsize; indexrgb++) {
						if (RValue >= colorrange[indexrgb][0] && RValue <= colorrange[indexrgb][1] &&
							GValue >= colorrange[indexrgb][2] && GValue <= colorrange[indexrgb][3] &&
							BValue >= colorrange[indexrgb][4] && BValue <= colorrange[indexrgb][5]) {
							result_tempgroup.at<uchar>(r - int(this->maskrect.y), c - int(this->maskrect.x)) = colorrange[indexrgb][6];
							break;
						}
					}
				}
			}
		}

		//[3]
		ImageOutputGrey_groups.push_back(result_tempgroup);
		this->ImageOutputGrey += result_tempgroup;
	}
	//




	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	//【3】
	this->ImageOutputColor_groups.clear();
	this->PixelsOutput_groups.clear();
	//
	if (this->IfCountColorImage_Result) {
		this->ImageOutputColor = CountImageOutputColor(this->ImageOutputGrey);
	}
	if (this->IfCountPixelsnum_Result) {
		PixelsOutput = 0;
		for (int r = 0; r < this->ImageOutputGrey.rows; r++) {
			uchar* data = this->ImageOutputGrey.ptr<uchar>(r);
			for (int c = 0; c < this->ImageOutputGrey.cols; c++) {
				if (data[c] != 0) {
					PixelsOutput++;
				}
			}
		}
	}
	//
	if (this->IfCountColorImage_GroupResults) {
		for (int i = 0; i < this->ImageOutputGrey_groups.size(); i++) {
			cv::Mat temp = CountImageOutputColor(this->ImageOutputGrey_groups[i]);
			this->ImageOutputColor_groups.push_back(temp);
		}
	}
	if (this->IfCountPixelsnum_GroupResults) {
		for (int i = 0; i < this->ImageOutputGrey_groups.size(); i++) {
			int PixelsOutputtemp = 0;
			for (int r = 0; r < this->ImageOutputGrey_groups[i].rows; r++) {
				uchar* data = this->ImageOutputGrey_groups[i].ptr<uchar>(r);
				for (int c = 0; c < this->ImageOutputGrey_groups[i].cols; c++) {
					if (data[c] != 0) {
						PixelsOutputtemp++;
					}
				}
			}
			this->PixelsOutput_groups.push_back(PixelsOutputtemp);
		}
	}






	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	return true;
}






cv::Mat ColorExtractorTool::CountImageOutputColor(cv::Mat& ImageInputGray) {
	if (this->flagMask == 0) {
		this->maskrect.x = 0;
		this->maskrect.y = 0;
		this->maskrect.width = this->ImageInputRGB.cols;
		this->maskrect.height = this->ImageInputRGB.rows;
	}
	//
	cv::Mat ImageOutputColor_;
	if (this->ImageOutputGrey.cols == this->maskrect.width && this->ImageOutputGrey.rows == this->maskrect.height) {
		ImageOutputColor_ = this->ImageInputRGB.clone();
		//
		int height = this->ImageOutputGrey.rows;
		int width = this->ImageOutputGrey.cols;
		//
		for (int r = 0; r < height; r++) {
			uchar* datagrey = ImageInputGray.ptr<uchar>(r);
			cv::Vec3b* datacolor = ImageOutputColor_.ptr<cv::Vec3b>(r + this->offsetMaskCut_y) + this->offsetMaskCut_x;
			for (int c = 0; c < width; c++) {
				if (datagrey[c] == 0) {
					//
					datacolor[c][0] = 0;
					datacolor[c][1] = 0;
					datacolor[c][2] = 0;
				}
			}
		}
		return ImageOutputColor_;
	}
	return cv::Mat();
}




bool ColorExtractorTool::AddColorElement(int indexgroup, InsColorExtractorElement& colorelement) {
	if (indexgroup >= 0 && indexgroup <= this->ColorGroups.size() - 1) {
		this->ColorGroups[indexgroup].ColorExtractorElements.push_back(colorelement);

	}
	return false;
}



bool ColorExtractorTool::DeleteColorElement(int indexgroup, int indexelement) {
	if (indexgroup >= 0 && indexgroup <= this->ColorGroups.size() - 1) {
		if (indexelement >= 0 && indexelement <= this->ColorGroups[indexgroup].ColorExtractorElements.size() - 1) {
			//
			this->ColorGroups[indexgroup].ColorExtractorElements.erase(this->ColorGroups[indexgroup].ColorExtractorElements.begin() + indexelement);
			return true;
		}
	}
	return false;
}



bool ColorExtractorTool::GetColors(InsColorExtractorElement& colorelement,cv::Mat& image, ccInsRectangle region) {
	//[1]处理ROI
	int height = image.rows;
	int width = image.cols;
	int rStart = max(0, (int)round(region.Y));
	int rEnd = min(height - 1, (int)round(region.Y + region.Height));
	int cStart = max(0, (int)round(region.X));
	int cEnd = min(width - 1, (int)round(region.X + region.Width));



	//[2]计算输入图像在ROI内的灰度统计
	vector<int> ColorHistograms(16777216, 0);     //按RGB顺序，（r,g,b）的索引号为r*65536+g*256+b
	for (int r = rStart; r <= rEnd; r++) {
		cv::Vec3b* data = image.ptr<cv::Vec3b>(r);
		for (int c = cStart; c <= cEnd; c++) {
			cv::Vec3b colornow = data[c];
			ColorHistograms[colornow[2] * 65536 + colornow[1] * 256 + colornow[0]]++;
			////testcode
			ColorHistograms[max(min((colornow[2] + 1),255),0) * 65536 + colornow[1] * 256 + colornow[0]]++;
			ColorHistograms[max(min((colornow[2] - 1), 255), 0) * 65536 + colornow[1] * 256 + colornow[0]]++;
			ColorHistograms[colornow[2] * 65536 + max(min((colornow[1] + 1), 255), 0) * 256 + colornow[0]]++;
			ColorHistograms[colornow[2] * 65536 + max(min((colornow[1] - 1), 255), 0) * 256 + colornow[0]]++;
			ColorHistograms[colornow[2] * 65536 + colornow[1] * 256 + max(min((colornow[0] + 1), 255), 0)]++;
			ColorHistograms[colornow[2] * 65536 + colornow[1] * 256 + max(min((colornow[0] - 1), 255), 0)]++;



		}
	}


	//[3]找出ColorHistograms中所有超过colorelement.MinimumPixelCount的色彩
	colorelement.colors.clear();
	for (int i = 0; i < 16777216; i++) {
		if (ColorHistograms[i] >= colorelement.MinimumPixelCount) {
			ccInsColorRGB colorrgb;
			colorrgb.B = i % 256;
			colorrgb.G = (i % 65536)/256;
			colorrgb.R = i / 65536;
			colorelement.colors.push_back(colorrgb);
		}
	}


	//[4]根据dilate参数对colorelement.colors进行扩展







	return true;
}






bool ColorExtractorTool::SetColorElement(int indexgroup, int indexelement, InsColorExtractorElement& colorelement) {
	if (indexgroup >= 0 && indexgroup <= this->ColorGroups.size() - 1) {
		if (indexelement >= 0 && indexelement <= this->ColorGroups[indexgroup].ColorExtractorElements.size() - 1) {
			this->ColorGroups[indexgroup].ColorExtractorElements[indexelement] = colorelement;


			return true;
		}
	}
	return false;
}





bool ColorExtractorTool::AddColorGroup(int enabled, int sequentially) {
	InsColorExtractorGroup newgroup;
	newgroup.Enabled = enabled;
	newgroup.IfInOrder = sequentially;
	this->ColorGroups.push_back(newgroup);
	return true;
}



bool ColorExtractorTool::DeleteColorGroup(int index) {
	if (index >= 0 && index <= this->ColorGroups.size() - 1) {
		//
		this->ColorGroups.erase(this->ColorGroups.begin() + index);

		return true;
	}
	return false;
}



bool ColorExtractorTool::SetColorGroup(int index, InsColorExtractorGroup ColorGroup) {
	if (index >= 0 && index <= this->ColorGroups.size() - 1) {
		//
		this->ColorGroups[index] = ColorGroup;

		return true;
	}
	return false;
}




