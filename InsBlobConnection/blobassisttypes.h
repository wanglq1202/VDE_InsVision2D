#pragma once
#include <cmath>
#include <ctime>
#include<opencv2/opencv.hpp>
#include <opencv2\highgui\highgui.hpp>  
#include <algorithm>
#include <stdlib.h>
#include <numeric>
#include <vector>
#include <iostream>
#include <Eigen/Dense>
#include <Eigen/Geometry>
#include <Eigen/Core>
#include"OBB.h"

using namespace std;
using namespace Eigen;

//【1】提取连通域
struct Run {
	int start;
	int end;
	int rownum;
	int label;

	Run(int _start, int _end, int _rownum, int _label) {
		start = _start;
		end = _end;
		rownum = _rownum;
		label = _label;
	}
	Run(int _start, int _end, int _rownum) {
		start = _start;
		end = _end;
		rownum = _rownum;
		label = 0;
	}
	Run() {
		start = 0;
		end = 0;
		rownum = 0;
		label = 0;
	}
};


struct RunSimple {
	int start;
	int end;
	int label;

	RunSimple(int _start, int _end,  int _label) {
		start = _start;
		end = _end;
		label = _label;
	}
	RunSimple() {
		start = 0;
		end = 0;
		label = 0;
	}
};




struct Region {
	int rowstart;
	int rowend;
	vector<vector<int>> col_informations;
	int area;

	Region() {
		rowstart = -1;
		rowend = -1;
		col_informations = {};
		area = 0;
	}
};




struct Region_colMajor {
	int colstart;
	int colend;
	vector<vector<int>> row_informations;
	int area;

	Region_colMajor() {
		colstart = -1;
		colend = -1;
		row_informations = {};
		area = 0;
	}
};



struct Region_Points {
	vector<cv::Point> points;
	int area;

	Region_Points() {
		points = {};
		area = 0;
	}
};




//【2】提取轮廓
//双向链表，用于表示轮廓
struct Nodecontour {
	cv::Point data;
	Nodecontour* next;
	Nodecontour* prev;

	Nodecontour(cv::Point _data, Nodecontour* _next, Nodecontour* _prev) {
		data = _data;
		next = _next;
		prev = _prev;
	}

	Nodecontour(int _datax, int _datay, Nodecontour* _next, Nodecontour* _prev) {
		data = cv::Point(_datax, _datay);
		next = _next;
		prev = _prev;
	}


};

class ContoursLinkedList {
public:
	ContoursLinkedList() : head(nullptr), tail(nullptr) {}

	// 头部插入1[加判断]
	void insertFront__(cv::Point data) {
		Nodecontour* newNode = new Nodecontour(data, head, nullptr);


		if (head) {
			head->prev = newNode;
		}
		else {
			tail = newNode;
		}

		head = newNode;
		Size++;
	}


	// 头部插入2[加判断]
	void insertFront__(int datax, int datay) {
		Nodecontour* newNode = new Nodecontour(datax, datay, head, nullptr);

		if (head) {   //head
			head->prev = newNode;
		}
		else {
			tail = newNode;
		}

		head = newNode;
		Size++;
	}


	// 头部插入3[加判断]
	void insertFront__(ContoursLinkedList data1) {
		if (data1.head) {
			head->prev = data1.tail;
			head = data1.head;
		}
		Size += data1.Size;
	}



	// 头部插入1-1
	void insertFront(cv::Point data) {
		Nodecontour* newNode = new Nodecontour(data, head, nullptr);
		//
		head->prev = newNode;

		head = newNode;
		Size++;
	}


	// 头部插入2-1
	void insertFront(int datax, int datay) {
		Nodecontour* newNode = new Nodecontour(datax, datay, head, nullptr);
		//
		head->prev = newNode;
		head = newNode;
		Size++;
	}


	// 头部插入3-1
	void insertFront(ContoursLinkedList data1) {
		if (data1.head) {
			head->prev = data1.tail;
			head = data1.head;
		}
		Size += data1.Size;
	}






	// 尾部插入1[加判断]
	void insertBack__(cv::Point data) {
		Nodecontour* newNode = new Nodecontour(data, nullptr, tail);
		//
		if (Size > 0) {    //tail
			tail->next = newNode;
		}
		else {
			head = newNode;
		}
		Size++;
		tail = newNode;
	}


	// 尾部插入2[加判断]
	void insertBack__(int datax, int datay) {
		Nodecontour* newNode = new Nodecontour(datax, datay, nullptr, tail);


		if (Size > 0) {
			tail->next = newNode;
		}
		else {
			head = newNode;
		}
		Size++;
		tail = newNode;
	}


	// 尾部插入3[加判断]
	void insertBack__(ContoursLinkedList data1) {
		if (data1.head) {
			if (Size > 0) {
				tail->next = data1.head;
				tail = data1.tail;
			}
			else {
				head = data1.head;
				tail = data1.tail;

			}
		}
		Size += data1.Size;
	}


	// 尾部插入1-1
	void insertBack(cv::Point data) {
		Nodecontour* newNode = new Nodecontour(data, nullptr, tail);
		tail->next = newNode;
		Size++;
		tail = newNode;
	}


	// 尾部插入2-1
	void insertBack(int datax, int datay) {
		Nodecontour* newNode = new Nodecontour(datax, datay, nullptr, tail);

		tail->next = newNode;
		Size++;
		tail = newNode;
	}


	// 尾部插入3-1
	void insertBack(ContoursLinkedList data1) {
		if (data1.head) {
			tail->next = data1.head;
			tail = data1.tail;
		}
		Size += data1.Size;
	}


	//释放链表
	void releaseContoursLinkedList() {
		while (head) {
			Nodecontour* temp = head;
			head = head->next;
			delete temp;
		}
		head = nullptr;
		tail = nullptr;
		Size = 0;
	}





public:
	Nodecontour* head;
	Nodecontour* tail;
	int Size;
};


//【data:int】双向链表，用于表示轮廓
struct Nodecontour_int {
	int datax;
	int datay;
	Nodecontour_int* next;
	Nodecontour_int* prev;


	Nodecontour_int(int _datax, int _datay, Nodecontour_int* _next, Nodecontour_int* _prev) {
		datax = _datax;
		datay = _datay;
		next = _next;
		prev = _prev;
	}


};

class ContoursLinkedList_int {
public:
	ContoursLinkedList_int() : head(nullptr), tail(nullptr) {}


	// 头部插入2[加判断]
	void insertFront__(int datax, int datay) {
		Nodecontour_int* newNode = new Nodecontour_int(datax, datay, head, nullptr);

		if (head) {   //head
			head->prev = newNode;
		}
		else {
			tail = newNode;
		}

		head = newNode;
		Size++;
	}


	// 头部插入3[加判断]
	void insertFront__(ContoursLinkedList_int data1) {
		if (data1.head) {
			head->prev = data1.tail;
			head = data1.head;
		}
		Size += data1.Size;
	}


	// 头部插入2-1
	void insertFront(int datax, int datay) {
		Nodecontour_int* newNode = new Nodecontour_int(datax, datay, head, nullptr);
		//
		head->prev = newNode;
		head = newNode;
		Size++;
	}


	// 头部插入3-1
	void insertFront(ContoursLinkedList_int data1) {
		if (data1.head) {
			head->prev = data1.tail;
			head = data1.head;
		}
		Size += data1.Size;
	}






	// 尾部插入2[加判断]
	void insertBack__(int datax, int datay) {
		Nodecontour_int* newNode = new Nodecontour_int(datax, datay, nullptr, tail);


		if (Size > 0) {
			tail->next = newNode;
		}
		else {
			head = newNode;
		}
		Size++;
		tail = newNode;
	}


	// 尾部插入3[加判断]
	void insertBack__(ContoursLinkedList_int data1) {
		if (data1.head) {
			if (Size > 0) {
				tail->next = data1.head;
				tail = data1.tail;
			}
			else {
				head = data1.head;
				tail = data1.tail;

			}
		}
		Size += data1.Size;
	}



	// 尾部插入2-1
	void insertBack(int datax, int datay) {
		Nodecontour_int* newNode = new Nodecontour_int(datax, datay, nullptr, tail);

		tail->next = newNode;
		Size++;
		tail = newNode;
	}


	// 尾部插入3-1
	void insertBack(ContoursLinkedList_int data1) {
		if (data1.head) {
			tail->next = data1.head;
			tail = data1.tail;
		}
		Size += data1.Size;
	}


	//释放链表
	void releaseContoursLinkedList() {
		while (head) {
			Nodecontour_int* temp = head;
			head = head->next;
			delete temp;
		}
		head = nullptr;
		tail = nullptr;
		Size = 0;
	}





public:
	Nodecontour_int* head;
	Nodecontour_int* tail;
	int Size;
};







//单向链表，用于表示索引
struct NodeInt {
	int data;
	NodeInt* next;
	//NodeInt* prev;

	NodeInt(int _data, NodeInt* _next) {
		data = _data;
		next = _next;
	}
};

class IndexessLinkedList {
public:
	IndexessLinkedList() : head(nullptr), tail(nullptr) {}


	// 尾部插入1[加判断]
	void insertBack(int data) {
		//【实现1】
		NodeInt* newNode = new NodeInt(data, nullptr);

		if (Size > 0) {    //tail
			tail->next = newNode;
		}
		else {
			head = newNode;
		}
		Size++;
		tail = newNode;

	}


	// 尾部插入2[加判断]
	void insertBack(IndexessLinkedList data1) {
		if (data1.head) {
			if (tail) {
				tail->next = data1.head;
				tail = data1.tail;
			}
			else {
				head = data1.head;
				tail = data1.tail;

			}

		}
		Size += data1.Size;;
	}




	//释放链表
	void releaseIndexessLinkedList() {
		while (head) {
			NodeInt* temp = head;
			head = head->next;
			delete temp;
		}
		head = nullptr;
		tail = nullptr;
		Size = 0;
	}


public:
	NodeInt* head;
	NodeInt* tail;
	int Size;
};



struct RunLength {
	cv::Point runStart;
	cv::Point runEnd;
	int start;
	int end;

	RunLength() {
		runStart.x = 0;
		runStart.y = 0;
		runEnd.x = 0;
		runEnd.y = 0;
		start = 0;
		end = 0;
	}


	RunLength(int start_, int end_, int rownum_) {
		runStart.x = start_;
		runStart.y = rownum_;
		runEnd.x = end_;
		runEnd.y = rownum_;
		//
		start = start_;
		end = end_;
	}
};




//计算过程中用到的轮廓结构体
struct ContourNew {
	ContoursLinkedList ContourLeft;
	//std::vector<cv::Point> ContourLeft;
	//
	int type;        //true是外轮廓，false是外轮廓
	int IfActive;     //活跃程度：-1：已合并到其他轮廓中，0：已完成轮廓；1：还在生长中的轮廓


	//IndexessLinkedList  IndexBrother;
	//IndexessLinkedList  IndexSon;
	std::vector<int>  IndexBrother;
	std::vector<int>  IndexSon;


	//左轮廓尾点和右轮廓尾点
	//cv::Point LeftLastPoint;
	//cv::Point RightLastPoint;
	//vector<cv::Point> ContourRight;
	//int  IndexOri;        //初始索引号

	//void clear() {
	//	ContourLeft.clear();
	//	IndexBrother.clear();
	//	IndexSon.clear();
	//}

};


struct ContourSimple {
	ContoursLinkedList ContourLeft;
	//
	ContoursLinkedList ContourLeftSubPixel;
	//
	int IfActive;     //活跃程度：-1：已合并到其他轮廓中，0：已完成轮廓；1：还在生长中的轮廓
	//
	int type;        //true是外轮廓，false是外轮廓
	int IfMajor;      //是否为父轮廓
};


struct ContourSimple_new {
	// 
	int ContourLeftheadx;
	int ContourLeftheady;
	int ContourLefttailx;
	int ContourLefttaily;
	//
	//ContoursLinkedList ContourLeft;
	ContoursLinkedList_int ContourLeftSubPixel;
	//
	int IfActive;     //活跃程度：-1：已合并到其他轮廓中，0：已完成轮廓；1：还在生长中的轮廓
	//
	int type;        //true是外轮廓，false是外轮廓
	int IfMajor;      //是否为父轮廓
};







struct contourFeature {
	cv::Point leftpoint;
	cv::Point rightpoint;
	int activecontourindex;

	contourFeature() {
		leftpoint = cv::Point();
		rightpoint = cv::Point();
		activecontourindex = -1;
	}

	contourFeature(cv::Point leftpoint_, cv::Point rightpoint_, int activecontourindex_) {
		leftpoint = leftpoint_;
		rightpoint = rightpoint_;
		activecontourindex = activecontourindex_;
	}

	contourFeature(int leftpoint_x, int leftpoint_y, int rightpoint_x, int rightpoint_y, int activecontourindex_) {
		leftpoint.x = leftpoint_x;
		leftpoint.y = leftpoint_y;
		rightpoint.x = rightpoint_x;
		rightpoint.y = rightpoint_y;
		activecontourindex = activecontourindex_;
	}
};