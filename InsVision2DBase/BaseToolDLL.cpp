#include "pch.h"
#include "BaseToolDLL.h"




//extern "C" BaseTOOLDLL_API void CreateInsBaseInstance(InsVision2DBase *& insbase)
//{
//	insbase = new InsVision2DBase();
//}
//
//
//extern "C" BaseTOOLDLL_API void DestroyInsBaseInstance(InsVision2DBase *insbase)
//{
//	if (insbase != NULL)
//		delete insbase;
//}




extern "C" BaseTOOLDLL_API void SetParameters_ROI(InsVision2DBase *base, int iffast) {
	base->IfFast = iffast;                   //速度优先还是精度有限
}




//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////【1】主ROI

//绘制ROI--椭圆
extern "C" BaseTOOLDLL_API int SetRegion_Ellipse(InsVision2DBase *base, ccInsEllipse ellipse, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	if (base->IfFast==0) {
		return base->CreateMaskCut(InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation), inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
	}
	else {
		return base->CreateMaskCut_fast(InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation), inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
	}
}


//绘制ROI--点集
extern "C" BaseTOOLDLL_API int SetRegion_Polygon(InsVision2DBase *base, ccInsPolygon polygon, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	InsPolygon Polygons;
	int num = polygon.NumPoints;
	for (int i = 0; i < num; i++) {
		Polygons.points.emplace_back(polygon.Xs[i], polygon.Ys[i]);
	}
	//
	if (base->IfFast == 0) {
		return base->CreateMaskCut(Polygons, inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
	}
	else {
		return base->CreateMaskCut_fast(Polygons, inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
	}
}



//绘制ROI--矩形
extern "C" BaseTOOLDLL_API int SetRegion_Rectangle(InsVision2DBase *base, ccInsRectangle rectangle, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	if (base->IfFast == 0) {
		return base->CreateMaskCut(InsRectangle(rectangle.X, rectangle.Y, rectangle.Width, rectangle.Height), inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
	}
	else {
		return base->CreateMaskCut_fast(InsRectangle(rectangle.X, rectangle.Y, rectangle.Width, rectangle.Height), inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
	}
}





//绘制ROI--椭圆环
extern "C" BaseTOOLDLL_API int SetRegion_EllipticalAnnulusSection(InsVision2DBase *base, ccInsEllipticalAnnulusSection ellipsearc, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	if (base->IfFast == 0) {
		return base->CreateMaskCut(InsEllipticalAnnulusSection(ellipsearc.CenterX, ellipsearc.CenterY, ellipsearc.RadiusX, ellipsearc.RadiusY, ellipsearc.RadiusSpan, ellipsearc.Rotation, ellipsearc.AngleStart, ellipsearc.AngleSpan),
			inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
	}
	else {
		return base->CreateMaskCut_fast(InsEllipticalAnnulusSection(ellipsearc.CenterX, ellipsearc.CenterY, ellipsearc.RadiusX, ellipsearc.RadiusY, ellipsearc.RadiusSpan, ellipsearc.Rotation, ellipsearc.AngleStart, ellipsearc.AngleSpan),
			inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
	}

}



//绘制ROI--椭圆
extern "C" BaseTOOLDLL_API int SetRegion_Ellipse_boundingbox(InsVision2DBase *base, ccInsEllipse ellipse, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	//blob->DrawMaskRegion(x,y, radiusL, radiusS,angle,  flag);
	return base->CreateMaskCut_boundingbox(InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation), inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);

}


//绘制ROI--点集
extern "C" BaseTOOLDLL_API int SetRegion_Polygon_boundingbox(InsVision2DBase *base, ccInsPolygon polygon, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	InsPolygon Polygons;
	int num = polygon.NumPoints;
	for (int i = 0; i < num; i++) {
		Polygons.points.emplace_back(polygon.Xs[i], polygon.Ys[i]);
	}
	return base->CreateMaskCut_boundingbox(Polygons, inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
}




//绘制ROI--椭圆环
extern "C" BaseTOOLDLL_API int SetRegion_EllipticalAnnulusSection_boundingbox(InsVision2DBase *base, ccInsEllipticalAnnulusSection ellipsearc, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	//blob->DrawMaskRegion(x,y, radiusL, radiusS,angle,  flag);
	return base->CreateMaskCut_boundingbox(InsEllipticalAnnulusSection(ellipsearc.CenterX, ellipsearc.CenterY, ellipsearc.RadiusX, ellipsearc.RadiusY, ellipsearc.RadiusSpan, ellipsearc.Rotation, ellipsearc.AngleStart, ellipsearc.AngleSpan),
		inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);

}




//不启用ROI
extern "C" BaseTOOLDLL_API int SetRegion_Void(InsVision2DBase *base, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	return base->CreateMaskCut( maskx, masky, maskwidth, maskheight);
}




//设置Mask
extern "C" BaseTOOLDLL_API int SetMaskImage(InsVision2DBase *base, ccInsImage MaskImage, int InputImageWidth, int InputImageHeight, double& maskx, double& masky, double&maskwidth, double& maskheight) {

	base->SetMaskImage(MaskImage, InputImageWidth,  InputImageHeight,  maskx, masky, maskwidth, maskheight);
	return true;
}


//设置Mask
extern "C" BaseTOOLDLL_API int SetMaskImageCut(InsVision2DBase *base, ccInsImage MaskImage,int offsetx,int offsety, int InputImageWidth, int InputImageHeight, double& maskx, double& masky, double&maskwidth, double& maskheight) {

	base->SetMaskImage(MaskImage, InputImageWidth, InputImageHeight, offsetx,offsety,maskx, masky, maskwidth, maskheight);
	return true;
}










//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////【2】副ROI

//绘制ROI--椭圆
extern "C" BaseTOOLDLL_API int SetRegion_Ellipse_Assist(InsVision2DBase *base, ccInsEllipse ellipse, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	if (base->IfFast == 0) {
		return base->CreateMaskCut_Assist(InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation), inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
	}
	else {
		return base->CreateMaskCut_Assist_fast(InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation), inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);

	}
}


//绘制ROI--点集
extern "C" BaseTOOLDLL_API int SetRegion_Polygon_Assist(InsVision2DBase *base, ccInsPolygon polygon, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	InsPolygon Polygons;
	int num = polygon.NumPoints;
	for (int i = 0; i < num; i++) {
		Polygons.points.push_back(cv::Point2f(polygon.Xs[i], polygon.Ys[i]));
	}
	//
	if (base->IfFast == 0) {
		return base->CreateMaskCut_Assist(Polygons, inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
	}
	else {
		return base->CreateMaskCut_Assist_fast(Polygons, inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
	}
}




//绘制ROI--椭圆环
extern "C" BaseTOOLDLL_API int SetRegion_EllipticalAnnulusSection_Assist(InsVision2DBase *base, ccInsEllipticalAnnulusSection ellipsearc, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	if (base->IfFast == 0) {
		return base->CreateMaskCut_Assist(InsEllipticalAnnulusSection(ellipsearc.CenterX, ellipsearc.CenterY, ellipsearc.RadiusX, ellipsearc.RadiusY, ellipsearc.RadiusSpan, ellipsearc.Rotation, ellipsearc.AngleStart, ellipsearc.AngleSpan),
			inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
	}
	else {
		return base->CreateMaskCut_Assist_fast(InsEllipticalAnnulusSection(ellipsearc.CenterX, ellipsearc.CenterY, ellipsearc.RadiusX, ellipsearc.RadiusY, ellipsearc.RadiusSpan, ellipsearc.Rotation, ellipsearc.AngleStart, ellipsearc.AngleSpan),
			inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
	}
}


//绘制ROI--椭圆
extern "C" BaseTOOLDLL_API int SetRegion_Ellipse_Assist_boundingbox(InsVision2DBase *base, ccInsEllipse ellipse, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	//blob->DrawMaskRegion(x,y, radiusL, radiusS,angle,  flag);
	return base->CreateMaskCut_Assist_boundingbox(InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation), inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);

}


//绘制ROI--点集
extern "C" BaseTOOLDLL_API int SetRegion_Polygon_Assist_boundingbox(InsVision2DBase *base, ccInsPolygon polygon, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	InsPolygon Polygons;
	for (int i = 0; i < polygon.NumPoints; i++) {
		Polygons.points.push_back(cv::Point2f(polygon.Xs[i], polygon.Ys[i]));
	}
	return base->CreateMaskCut_Assist_boundingbox(Polygons, inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
}






//绘制ROI--椭圆环
extern "C" BaseTOOLDLL_API int SetRegion_EllipticalAnnulusSection_Assist_boundingbox(InsVision2DBase *base, ccInsEllipticalAnnulusSection ellipsearc, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	//blob->DrawMaskRegion(x,y, radiusL, radiusS,angle,  flag);
	return base->CreateMaskCut_Assist_boundingbox(InsEllipticalAnnulusSection(ellipsearc.CenterX, ellipsearc.CenterY, ellipsearc.RadiusX, ellipsearc.RadiusY, ellipsearc.RadiusSpan, ellipsearc.Rotation, ellipsearc.AngleStart, ellipsearc.AngleSpan),
		inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);

}


//绘制ROI--矩形
extern "C" BaseTOOLDLL_API int SetRegion_Rectangle_Assist(InsVision2DBase *base, ccInsRectangle rectangle, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	if (base->IfFast == 0) {
		return base->CreateMaskCut_Assist(InsRectangle(rectangle.X, rectangle.Y, rectangle.Width, rectangle.Height), inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
	}
	else {
		return base->CreateMaskCut_Assist_fast(InsRectangle(rectangle.X, rectangle.Y, rectangle.Width, rectangle.Height), inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);

	}
}




//不启用ROI
extern "C" BaseTOOLDLL_API int SetRegion_Void_Assist(InsVision2DBase *base, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	return base->CreateMaskCut_Assist(maskx, masky, maskwidth, maskheight);
}




//设置Mask
extern "C" BaseTOOLDLL_API int SetMaskImage_Assist(InsVision2DBase *base, ccInsImage MaskImage, int InputImageWidth, int InputImageHeight, double& maskx, double& masky, double&maskwidth, double& maskheight) {

	base->SetMaskImage_Assist(MaskImage, InputImageWidth, InputImageHeight, maskx, masky, maskwidth, maskheight);
	return true;
}


//设置Mask
extern "C" BaseTOOLDLL_API int SetMaskImageCut_Assist(InsVision2DBase *base, ccInsImage MaskImage, int offsetx, int offsety, int InputImageWidth, int InputImageHeight, double& maskx, double& masky, double&maskwidth, double& maskheight) {

	base->SetMaskImage_Assist(MaskImage, InputImageWidth, InputImageHeight, offsetx, offsety, maskx, masky, maskwidth, maskheight);
	return true;
}





/////////////////////////////////////////////////////////////////////////////////////
extern "C" BaseTOOLDLL_API int GetROIImage(InsVision2DBase *base, cv::Mat* ROIImage, int& maskx, int& masky, int&maskwidth, int& maskheight) {
	*ROIImage = base->ImageMaskCut.clone();
	maskx = base->maskrect.x;
	masky = base->maskrect.y;
	maskwidth = base->maskrect.width;
	maskheight = base->maskrect.height;
	return true;
}




extern "C" BaseTOOLDLL_API int GetROIImage_Assist(InsVision2DBase *base, cv::Mat* ROIImage, int& maskx, int& masky, int&maskwidth, int& maskheight) {
	*ROIImage = base->ImageMaskCut_Assist.clone();
	maskx = base->maskrect_Assist.x;
	masky = base->maskrect_Assist.y;
	maskwidth = base->maskrect_Assist.width;
	maskheight = base->maskrect_Assist.height;
	return true;
}








//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////【3】计算ROI尺寸


extern "C" BaseTOOLDLL_API void  EllipseROIOffset(InsVision2DBase *base, ccInsEllipse ellipse, int InputImageWidth, int InputImageHeight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	base->EllipseROIOffset(InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation), InputImageWidth, InputImageHeight, maskx, masky, maskwidth, maskheight);
}


//
extern "C" BaseTOOLDLL_API void PolygonROIOffset(InsVision2DBase *base, ccInsPolygon polygon, int InputImageWidth, int InputImageHeight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	InsPolygon Polygons;
	int num = polygon.NumPoints;
	for (int i = 0; i < num; i++) {
		Polygons.points.push_back(cv::Point(polygon.Xs[i], polygon.Ys[i]));
	}
	//
	base->PolygonROIOffset(Polygons, InputImageWidth, InputImageHeight, maskx, masky, maskwidth, maskheight);

}




extern "C" BaseTOOLDLL_API void RectangleROIOffset(InsVision2DBase *base, ccInsRectangle rectangle, int InputImageWidth, int InputImageHeight, double& x, double& y, double&width, double& height) {
	base->RectangleROIOffset(InsRectangle(rectangle.X, rectangle.Y, rectangle.Width, rectangle.Height), InputImageWidth, InputImageHeight, x, y, width, height);
}