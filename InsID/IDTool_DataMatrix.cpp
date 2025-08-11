#include "pch.h"
#include "IDTool.h"
#include "idassist.h"
//
#include "MatSource.h"
#include <zxing/LuminanceSource.h>
#include <zxing/common/Counted.h>
#include <zxing/Reader.h>
//
#include <zxing/common/GlobalHistogramBinarizer.h>
#include <zxing/DecodeHints.h>
#include <zxing/MultiFormatReader.h>
#include <zxing/oned/CodaBarReader.h>
#include <zxing/oned/Code39Reader.h>
#include <zxing/oned/Code93Reader.h>
#include <zxing/oned/Code128Reader.h>
#include <zxing/oned/Code128Reader.h>
#include <zxing/qrcode/QRCodeReader.h>
#include <zxing/datamatrix/DataMatrixReader.h>
//
#include <future>
#include <chrono>
#include <exception>

//【1】
IDTool_DataMatrix::IDTool_DataMatrix() {
	m_iMaxTime = 500;
	m_iNumMax = 10;
}




//【2】
IDTool_DataMatrix::IDTool_DataMatrix(double time, int numMax) {
	m_iMaxTime = time;
	m_iNumMax = numMax;
}



bool IDTool_DataMatrix::SetParameters(ParamNamesID param) {
	m_iMaxTime = param.m_iMaxTime_ID;
	m_iNumMax = param.m_iNumMax_ID;
	return true;
}





//【3】稳定版本

//bool IDTool_DataMatrix::Run() {
//	if (this->flagMask == 0) {
//		//【无roi】
//		this->Text.clear();
//		this->Locates.clear();
//		this->PPMs.clear();
//		//
//		Mat imageinput;
//		if (this->ImageInput.channels() == 1) {
//			cvtColor(this->ImageInput, imageinput, COLOR_GRAY2RGB);
//		}
//		else {
//			imageinput = this->ImageInput.clone();    //
//		}
//		//
//		DmtxImage *img;
//		img = dmtxImageCreate(imageinput.data, imageinput.cols, imageinput.rows, DmtxPack24bppRGB);
//		DmtxDecode *dec = dmtxDecodeCreate(img, 1);
//		//// 增加超时时间。
//		DmtxTime beginTime = dmtxTimeNow();	// 根据系统设置情况，获得当前时间
//		DmtxTime stopTime = dmtxTimeAdd(beginTime, m_iMaxTime);
//		for (;;) {
//			if (img != nullptr && dec != nullptr) {
//				DmtxMessage*msg = nullptr;
//				DmtxRegion* reg = nullptr;
//				reg = dmtxRegionFindNext(dec, &stopTime);
//				if (reg != nullptr) {
//					msg = dmtxDecodeMatrixRegion(dec, reg, DmtxUndefined);
//					if (msg != NULL) {
//						this->Text.push_back((char*)msg->output);
//						this->PPMs.push_back(-1);
//						//构建码的定位框
//						int width = imageinput.cols;
//						cv::Point2d p11 = cv::Point2d(width - reg->leftLine.locPos.X, reg->leftLine.locPos.Y);
//						cv::Point2d p12 = cv::Point2d(width - reg->leftLine.locNeg.X, reg->leftLine.locNeg.Y);
//						cv::Point2d p21 = cv::Point2d(width - reg->bottomLine.locPos.X, reg->bottomLine.locPos.Y);
//						cv::Point2d p22 = cv::Point2d(width - reg->bottomLine.locNeg.X, reg->bottomLine.locNeg.Y);
//
//						InsLine line1 = InsLine(p11, p12);
//						InsLine line2 = InsLine(p21, p22);
//						int numpoints;
//						double intersectionx, intersectiony, temp;
//						insmathobject.IntersectLineLine(line1, line2, numpoints, intersectionx, intersectiony, temp);
//						cv::Point2d p3, p4;
//						if (insmathobject.distancepointpoint(p11, cv::Point2d(intersectionx, intersectiony)) < insmathobject.distancepointpoint(p12, cv::Point2d(intersectionx, intersectiony))) {
//							p3 = p12;
//						}
//						else {
//							p3 = p11;
//						}
//						if (insmathobject.distancepointpoint(p21, cv::Point2d(intersectionx, intersectiony)) < insmathobject.distancepointpoint(p22, cv::Point2d(intersectionx, intersectiony))) {
//							p4 = p22;
//						}
//						else {
//							p4 = p21;
//						}
//						this->Locates.push_back(getRotatedrect(p4, p3, reg->bottomAngle));
//						if (this->Locates.size() == m_iNumMax) {
//							break;
//						}
//					}
//				}
//				else {
//					//Text.push_back("unrecognizable");
//					dmtxRegionDestroy(&reg);
//					dmtxMessageDestroy(&msg);
//					break;
//				}
//				dmtxRegionDestroy(&reg);
//				dmtxMessageDestroy(&msg);
//			}
//			else {
//				break;
//			}
//		}
//	}
//	else {
//		//【有roi】
//		this->Text.clear();
//		this->Locates.clear();
//		this->PPMs.clear();
//		//
//		if (this->maskrect.height == 0 || this->maskrect.width == 0) {
//			return true;
//		}
//		//
//		if (this->ImageInput.channels() == 1) {
//			cvtColor(this->ImageInput, this->ImageInput, COLOR_GRAY2RGB);
//		}
//		//
//		Mat imageinput = cv::Mat::zeros(this->maskrect.height, this->maskrect.width, CV_8UC3);
//		for (int r = 0; r < this->maskrect.height; r++) {
//			uchar* maskdata = this->ImageMaskCut.ptr<uchar>(r);
//			Vec3b* ImageInputdata = this->ImageInput.ptr<Vec3b>(r + this->offsetMaskCut_y);
//			//
//			Vec3b* imageinputdata = imageinput.ptr<Vec3b>(r);
//			for (int c = 0; c < this->maskrect.width; c++) {
//				if (maskdata[c] == 1) {
//					imageinputdata[c] = ImageInputdata[c + this->offsetMaskCut_x];
//				}
//			}
//		}
//		//
//		DmtxImage *img;
//		img = dmtxImageCreate(imageinput.data, imageinput.cols, imageinput.rows, DmtxPack24bppRGB);
//		//// 增加超时时间。
//		DmtxDecode *dec = dmtxDecodeCreate(img, 1);
//		//// 增加超时时间。
//		DmtxTime beginTime = dmtxTimeNow();	// 根据系统设置情况，获得当前时间
//		DmtxTime stopTime = dmtxTimeAdd(beginTime, m_iMaxTime);
//		//
//		cv::Point2d offset(this->offsetMaskCut_x,this->offsetMaskCut_y);
//		for (;;) {
//			if (img != nullptr && dec != nullptr) {
//				DmtxMessage*msg = nullptr;
//				DmtxRegion* reg = nullptr;
//				reg = dmtxRegionFindNext(dec, &stopTime);
//				if (reg != nullptr) {
//					msg = dmtxDecodeMatrixRegion(dec, reg, DmtxUndefined);
//					if (msg != NULL) {
//						this->Text.push_back((char*)msg->output);
//						this->PPMs.push_back(-1);
//						//构建码的定位框
//						int width = imageinput.cols;
//						cv::Point2d p11 = cv::Point2d(width - reg->leftLine.locPos.X, reg->leftLine.locPos.Y) + offset;
//						cv::Point2d p12 = cv::Point2d(width - reg->leftLine.locNeg.X, reg->leftLine.locNeg.Y) + offset;
//						cv::Point2d p21 = cv::Point2d(width - reg->bottomLine.locPos.X, reg->bottomLine.locPos.Y) + offset;
//						cv::Point2d p22 = cv::Point2d(width - reg->bottomLine.locNeg.X, reg->bottomLine.locNeg.Y) + offset;
//
//						InsLine line1 = InsLine(p11, p12);
//						InsLine line2 = InsLine(p21, p22);
//						int numpoints;
//						double intersectionx, intersectiony, temp;
//						insmathobject.IntersectLineLine(line1, line2, numpoints, intersectionx, intersectiony, temp);
//						cv::Point2d p3, p4;
//						if (insmathobject.distancepointpoint(p11, cv::Point2d(intersectionx, intersectiony)) < insmathobject.distancepointpoint(p12, cv::Point2d(intersectionx, intersectiony))) {
//							p3 = p12;
//						}
//						else {
//							p3 = p11;
//						}
//						if (insmathobject.distancepointpoint(p21, cv::Point2d(intersectionx, intersectiony)) < insmathobject.distancepointpoint(p22, cv::Point2d(intersectionx, intersectiony))) {
//							p4 = p22;
//						}
//						else {
//							p4 = p21;
//						}
//
//
//						cv::RotatedRect rectbounding = getRotatedrect(p4, p3, reg->bottomAngle);
//						this->Locates.push_back(rectbounding);
//
//						//
//
//
//						if (this->Locates.size() == m_iNumMax) {
//							break;
//						}
//					}
//				}
//				else {
//					//Text.push_back("unrecognizable");
//					dmtxRegionDestroy(&reg);
//					dmtxMessageDestroy(&msg);
//					break;
//				}
//				dmtxRegionDestroy(&reg);
//				dmtxMessageDestroy(&msg);
//			}
//			else {
//				break;
//			}
//		}
//		return true;
//	}
//
//
//}


string DMCodeDecode(cv::Mat rectDMCodeGray, vector<cv::Point>& boundingbox)
{
	boundingbox.clear();
	std::string str;
	try
	{
		zxing::Ref<zxing::LuminanceSource> sourceImg = MatSource::create(rectDMCodeGray);
		zxing::Ref<zxing::Reader> reader;
		reader.reset(new zxing::datamatrix::DataMatrixReader);
		zxing::Ref<zxing::Binarizer> binarizer(new zxing::GlobalHistogramBinarizer(sourceImg));
		zxing::Ref<zxing::BinaryBitmap> bitmap(new zxing::BinaryBitmap(binarizer));
		zxing::Ref<zxing::Result> result(reader->decode(bitmap, zxing::DecodeHints(zxing::DecodeHints::DATA_MATRIX_HINT)));
		str = result->getText()->getText();
		//
		for (int i = 0; i < result->getResultPoints()->size(); i++) {
			boundingbox.emplace_back(result->getResultPoints()[i]->getX(), result->getResultPoints()[i]->getY());
		}
	}
	catch (...)
	{
		str = "";
	}
	return str;
}



std::vector<cv::Point> points_RotatedRect_int(cv::RotatedRect rect) {
	std::vector<cv::Point> Points(4);
	//
	double _angle = rect.angle * CV_PI / 180.;   //cv::RotatedRect的angle为角度，此处强转为rad
	float b = (float)cos(_angle)*0.5f;
	float a = (float)sin(_angle)*0.5f;
	Points[0].x = rect.center.x - a * rect.size.height - b * rect.size.width;
	Points[0].y = rect.center.y + b * rect.size.height - a * rect.size.width;
	Points[1].x = rect.center.x + a * rect.size.height - b * rect.size.width;
	Points[1].y = rect.center.y - b * rect.size.height - a * rect.size.width;
	Points[2].x = 2 * rect.center.x - Points[0].x;
	Points[2].y = 2 * rect.center.y - Points[0].y;
	Points[3].x = 2 * rect.center.x - Points[1].x;
	Points[3].y = 2 * rect.center.y - Points[1].y;
	//
	return Points;
}





bool IDTool_DataMatrix::Run() {
	m_iMaxTime /= 4;
	//【无roi】
	this->Text.clear();
	this->Locates.clear();
	this->PPMs.clear();
	//


	start = static_cast<double>(cv::getTickCount());


	//
	cv::Mat imageinput;
	if (this->ImageInput.channels() == 1) {
		cvtColor(this->ImageInput, imageinput, cv::COLOR_GRAY2RGB);
	}
	else {
		imageinput = this->ImageInput.clone();    //
	}
	//

	if (this->flagMask != 0) {
		imageinput = imageinput(this->maskrect.Trans()).clone();
	}
	if (imageinput.cols == 0 || imageinput.rows == 0) {
		return false;
	}


	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());


	//【第一遍读码-1】
	DmtxImage *img;
	img = dmtxImageCreate(imageinput.data, imageinput.cols, imageinput.rows, DmtxPack24bppRGB);
	DmtxDecode *dec = dmtxDecodeCreate(img, 1);


	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());

	//
	DmtxTime beginTime = dmtxTimeNow();	//获得当前时间
	DmtxTime stopTime = dmtxTimeAdd(beginTime, m_iMaxTime);
	for (;;) {
		if (img != nullptr && dec != nullptr) {


			start = static_cast<double>(cv::getTickCount());



			DmtxMessage*msg = nullptr;
			DmtxRegion* reg = nullptr;
			reg = dmtxRegionFindNext(dec, &stopTime);


			time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
			start = static_cast<double>(cv::getTickCount());


			if (reg != nullptr) {
				msg = dmtxDecodeMatrixRegion(dec, reg, DmtxUndefined);
				if (msg != NULL) {
					this->Text.push_back((char*)msg->output);
					this->PPMs.push_back(-1);
					//构建码的定位框
					int width = imageinput.cols;
					int height = imageinput.rows;
					//
					cv::Point2f ptt(reg->topLoc.X, reg->topLoc.Y);
					cv::Point2f prr(reg->rightLoc.X, reg->rightLoc.Y);
					cv::Point2f pbb(reg->bottomLoc.X, reg->bottomLoc.Y);
					cv::Point2f pll(reg->leftLoc.X, reg->leftLoc.Y);
					//
					InsLine linet = InsLine(ptt, DEG2RAD(reg->topAngle));
					InsLine liner = InsLine(prr, DEG2RAD(reg->rightAngle));
					InsLine lineb = InsLine(pbb, DEG2RAD(reg->bottomAngle));
					InsLine linel = InsLine(pll, DEG2RAD(reg->leftAngle));
					//
					int numpoints; double temp;
					cv::Point2d ptl, ptr, pbl, pbr;
					//
					insmathobject.IntersectLineLine(linet, linel, numpoints, ptl.x, ptl.y, temp);
					insmathobject.IntersectLineLine(linet, liner, numpoints, ptr.x, ptr.y, temp);
					insmathobject.IntersectLineLine(lineb, linel, numpoints, pbl.x, pbl.y, temp);
					insmathobject.IntersectLineLine(lineb, liner, numpoints, pbr.x, pbr.y, temp);
					//
					ptl.y = height - ptl.y;
					ptr.y = height - ptr.y;
					pbl.y = height - pbl.y;
					pbr.y = height - pbr.y;
					//
					vector<cv::Point2f> points = { ptl, ptr, pbl, pbr };
					this->Locates.push_back(cv::minAreaRect(points));
					//
					if (this->Locates.size() == m_iNumMax) {
						break;
					}
				}
			}
			else {
				//Text.push_back("unrecognizable");
				break;
			}





			time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
			start = static_cast<double>(cv::getTickCount());




			dmtxRegionDestroy(&reg);
			dmtxMessageDestroy(&msg);
		}
		else {
			break;
		}
	}
	//
	dmtxImageDestroy(&img);
	dmtxDecodeDestroy(&dec);


	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());


	//【第一遍读码-2】
	if(this->Text.size()<this->m_iNumMax)
	{
		cv::flip(imageinput, imageinput, 0);
		DmtxImage *img;
		img = dmtxImageCreate(imageinput.data, imageinput.cols, imageinput.rows, DmtxPack24bppRGB);
		DmtxDecode *dec = dmtxDecodeCreate(img, 1);
		//
		DmtxTime beginTime = dmtxTimeNow();	//获得当前时间
		DmtxTime stopTime = dmtxTimeAdd(beginTime, m_iMaxTime);
		for (;;) {
			if (img != nullptr && dec != nullptr) {
				DmtxMessage*msg = nullptr;
				DmtxRegion* reg = nullptr;
				reg = dmtxRegionFindNext(dec, &stopTime);
				if (reg != nullptr) {
					msg = dmtxDecodeMatrixRegion(dec, reg, DmtxUndefined);
					if (msg != NULL) {
						this->Text.push_back((char*)msg->output);
						this->PPMs.push_back(-1);
						//构建码的定位框
						int width = imageinput.cols;
						int height = imageinput.rows;
						//
						cv::Point2f ptt(reg->topLoc.X, reg->topLoc.Y);
						cv::Point2f prr(reg->rightLoc.X, reg->rightLoc.Y);
						cv::Point2f pbb(reg->bottomLoc.X, reg->bottomLoc.Y);
						cv::Point2f pll(reg->leftLoc.X, reg->leftLoc.Y);

						InsLine linet = InsLine(ptt, DEG2RAD(reg->topAngle));
						InsLine liner = InsLine(prr, DEG2RAD(reg->rightAngle));
						InsLine lineb = InsLine(pbb, DEG2RAD(reg->bottomAngle));
						InsLine linel = InsLine(pll, DEG2RAD(reg->leftAngle));


						int numpoints; double temp;
						cv::Point2d ptl, ptr, pbl, pbr;


						insmathobject.IntersectLineLine(linet, linel, numpoints, ptl.x, ptl.y, temp);
						insmathobject.IntersectLineLine(linet, liner, numpoints, ptr.x, ptr.y, temp);
						insmathobject.IntersectLineLine(lineb, linel, numpoints, pbl.x, pbl.y, temp);
						insmathobject.IntersectLineLine(lineb, liner, numpoints, pbr.x, pbr.y, temp);




						vector<cv::Point2f> points = { ptl, ptr, pbl, pbr };
						this->Locates.push_back(cv::minAreaRect(points));

						if (this->Locates.size() == m_iNumMax) {
							break;
						}
					}
				}
				else {
					//Text.push_back("unrecognizable");
					break;
				}
				dmtxRegionDestroy(&reg);
				dmtxMessageDestroy(&msg);
			}
			else {
				break;
			}
		}
		//
		dmtxImageDestroy(&img);
		dmtxDecodeDestroy(&dec);
	}




	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());






	//【第一遍读码-4】
	if (this->Text.size() < this->m_iNumMax)
	{
		cv::flip(imageinput, imageinput, -1);
		DmtxImage *img;
		img = dmtxImageCreate(imageinput.data, imageinput.cols, imageinput.rows, DmtxPack24bppRGB);
		DmtxDecode *dec = dmtxDecodeCreate(img, 1);
		//
		DmtxTime beginTime = dmtxTimeNow();	//获得当前时间
		DmtxTime stopTime = dmtxTimeAdd(beginTime, m_iMaxTime);
		for (;;) {
			if (img != nullptr && dec != nullptr) {
				DmtxMessage*msg = nullptr;
				DmtxRegion* reg = nullptr;
				reg = dmtxRegionFindNext(dec, &stopTime);
				if (reg != nullptr) {
					msg = dmtxDecodeMatrixRegion(dec, reg, DmtxUndefined);
					if (msg != NULL) {
						this->Text.push_back((char*)msg->output);
						this->PPMs.push_back(-1);
						//构建码的定位框
						int width = imageinput.cols;
						int height = imageinput.rows;
						//
						cv::Point2f ptt(reg->topLoc.X, reg->topLoc.Y);
						cv::Point2f prr(reg->rightLoc.X, reg->rightLoc.Y);
						cv::Point2f pbb(reg->bottomLoc.X, reg->bottomLoc.Y);
						cv::Point2f pll(reg->leftLoc.X, reg->leftLoc.Y);

						InsLine linet = InsLine(ptt, DEG2RAD(reg->topAngle));
						InsLine liner = InsLine(prr, DEG2RAD(reg->rightAngle));
						InsLine lineb = InsLine(pbb, DEG2RAD(reg->bottomAngle));
						InsLine linel = InsLine(pll, DEG2RAD(reg->leftAngle));


						int numpoints; double temp;
						cv::Point2d ptl, ptr, pbl, pbr;


						insmathobject.IntersectLineLine(linet, linel, numpoints, ptl.x, ptl.y, temp);
						insmathobject.IntersectLineLine(linet, liner, numpoints, ptr.x, ptr.y, temp);
						insmathobject.IntersectLineLine(lineb, linel, numpoints, pbl.x, pbl.y, temp);
						insmathobject.IntersectLineLine(lineb, liner, numpoints, pbr.x, pbr.y, temp);
						ptl.x = width - ptl.x;
						ptr.x = width - ptr.x;
						pbl.x = width - pbl.x;
						pbr.x = width - pbr.x;
						ptl.y = height - ptl.y;
						ptr.y = height - ptr.y;
						pbl.y = height - pbl.y;
						pbr.y = height - pbr.y;


						vector<cv::Point2f> points = { ptl, ptr, pbl, pbr };
						this->Locates.push_back(cv::minAreaRect(points));

						if (this->Locates.size() == m_iNumMax) {
							break;
						}
					}
				}
				else {
					//Text.push_back("unrecognizable");
					break;
				}
				dmtxRegionDestroy(&reg);
				dmtxMessageDestroy(&msg);
			}
			else {
				break;
			}
		}
		//
		dmtxImageDestroy(&img);
		dmtxDecodeDestroy(&dec);
	}




	time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




//【非极大值抑制】
	int CadidateAmount = this->Locates.size();
	if (CadidateAmount > 1)
	{
		int ValidAmountT = 1;                              //        未做任何旋转的模板尺寸
		for (int Y = 1; Y < CadidateAmount; Y++)
		{
			bool Flag = true;
			cv::Point2f Center1 = this->Locates[Y].center;
			float Angle1 = -this->Locates[Y].angle * PI / 180.0f;                        //        在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
			for (int X = 0; X < ValidAmountT; X++)
			{
				cv::Point2f Center2 = this->Locates[X].center;
				float Angle2 = -this->Locates[X].angle * PI / 180.0f;
				//计算任意两个多边形的重叠面积
				float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(this->Locates[Y].size.width), (int)(this->Locates[Y].size.height), Angle1,
					Center2, (int)(this->Locates[X].size.width), (int)(this->Locates[X].size.height), Angle2);

				// IOU即交并比，也就是两个多边形的交集面积除以并集面积。
				float UnionArea = this->Locates[Y].size.width * this->Locates[Y].size.height + this->Locates[X].size.width * this->Locates[X].size.height - OverlapArea;
				if (OverlapArea > UnionArea * 0.5 ||
					insmathobject.distancepointpoint(Center1.x, Center1.y, Center2.x, Center2.y) < 0.5*min(min(this->Locates[Y].size.width, this->Locates[Y].size.height), min(this->Locates[X].size.width, this->Locates[X].size.height)))
				{
					Flag = false;
					break;
				}
			}
			if (Flag == true)
			{
				this->Text[ValidAmountT] = this->Text[Y];
				this->Locates[ValidAmountT] = this->Locates[Y];
				this->PPMs[ValidAmountT] = this->PPMs[Y];
				//
				ValidAmountT++;
			}
		}
		CadidateAmount = ValidAmountT;
	}
	//CadidateAmount
	this->Text.erase(this->Text.begin() + CadidateAmount, this->Text.end());
	this->Locates.erase(this->Locates.begin() + CadidateAmount, this->Locates.end());
	this->PPMs.erase(this->PPMs.begin() + CadidateAmount, this->PPMs.end());
	//
	for (int i = 0; i < this->Locates.size(); i++) {
		this->Locates[i].center.x += this->offsetMaskCut_x;
		this->Locates[i].center.y += this->offsetMaskCut_y;

	}







	time5 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	return true;
}
