#include "pch.h"
#include"Getcontours_runs.h"
//#include"ins_logger.h"

int CountMinInt(vector<int> vec) {
	if (vec.size() == 0) {
		return -1;
	}
	int min = vec[0];
	for (int i = 0; i < vec.size(); i++) {
		if (vec[i] < min) {
			min = vec[i];
		}
	}
	return min;
}


int CountMinInt(vector<int> vec, int& index) {
	if (vec.size() == 0) {
		index = -1;
		return -1;
	}
	int min = vec[0];
	index = 0;
	for (int i = 0; i < vec.size(); i++) {
		if (vec[i] < min) {
			min = vec[i];
			index = i;
		}
	}
	return min;
}

int CountMaxInt(vector<int> vec) {
	if (vec.size() == 0) {
		return -1;
	}
	int max = vec[0];
	for (int i = 0; i < vec.size(); i++) {
		if (vec[i] > max) {
			max = vec[i];
		}
	}
	return max;
}


int CountMaxInt(vector<int> vec, int& index) {
	if (vec.size() == 0) {
		index = -1;
		return -1;
	}
	int max = vec[0];
	index = 0;
	for (int i = 0; i < vec.size(); i++) {
		if (vec[i] > max) {
			max = vec[i];
			index = i;
		}
	}
	return max;
}


//降序
template <typename T>
vector<size_t> sort_indexes_de(vector<T> &v)
{
	vector<size_t> idx(v.size());
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(),
		[&v](size_t i1, size_t i2) {return v[i1] > v[i2]; });//这样是降序，改成<就是升序了
	return idx;
}

//【实现1】升序
template <typename T>
vector<int> sort_indexes_as(vector<T> &v)
{
	vector<int> idx(v.size());
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(),
		[&v](int i1, int i2) {return v[i1] < v[i2]; });//这样是降序，改成<就是升序了
	return idx;
}



////vector
int find_contour(vector<cv::Point>& contour, cv::Point point) {
	//【1】实现1
	//int y = point.y;
	////int x = point.x;
	//for (int i = 0; i < contour.size(); i++) {
	//	if (contour[i].y == y) {
	//		if (contour[i].x == point.x) {
	//			return i;
	//		}
	//	}
	//}

	//【2】实现2
	//auto it = find(contour.begin(), contour.end(), point);
	//if (it != contour.end()) {
	//	return it - contour.begin();
	//}
	//return -1;

	//【3】实现3
	int x = point.x;
	int y = point.y;
	int index = 0;
	for (const cv::Point&element : contour) {
		if (element.x == x) {
			if (element.y == y) {
				return index;
			}
		}
		index++;
	}
	return -1;

	//【4】实现4



}

int find_contour(vector<cv::Point>& contour, vector<int>& contour_x, cv::Point point) {
	//【1】实现1
	int x = point.x;
	int y = point.y;
	int index = 0;
	//
	for (int&element : contour_x) {
		if (element == x) {
			if (contour[index].y == y) {
				return index;
			}
		}
		index++;
	}
	return -1;

}



////vector
int find_contour(vector<int>& contour_x, vector<int>& contour_y, cv::Point point) {

	int x = point.x;
	int y = point.y;
	//
	for (int i = 0; i < contour_x.size(); i++) {
		if (contour_x[i] == x) {
			if (contour_y[i] == y) {
				return i;
			}
		}
	}
	return -1;

}

////vector
int find_contour(vector<cv::Point>& contour, int x, int y) {
	int index = 0;
	for (const cv::Point& element : contour) {
		if (element.x == x) {
			if (element.y == y) {
				return index;
			}
		}
		index++;
	}
	return -1;
}


int find_contour_back(vector<cv::Point>& contour, cv::Point point) {
	//【1】实现1
	int y = point.y;
	int x = point.x;
	for (int i = contour.size() - 1; i >= 0; i--) {
		if (contour[i].y == y) {
			if (contour[i].x == point.x) {
				return i;
			}
		}
	}

}



int find_int(vector<int>& vt, int t) {
	//【1】实现1
	//for (int i = 0; i < vt.size(); i++) {
	//	if (vt[i] == t) {
	//		return i;
	//	}
	//}

	//【2】实现2
	//auto it = find(vt.begin(), vt.end(), t);
	//if (it != vt.end()) {
	//	return it - vt.begin();
	//}
	//return -1;

	//【3】实现3
	int index = 0;
	//
	for (const int &element : vt) {
		if (element == t) {
			return index;
		}
		index++;
	}
	return -1;



}

void find_int2(vector<int>& vt, int t1, int&index1, int t2, int&index2) {
	//【1】实现方式1
	//index1 = -1;
	//index2 = -1;
	//for (int i = 0; i < vt.size(); i++) {
	//	if (vt[i] == t1) {
	//		index1 = i;
	//	}
	//	if (vt[i] == t2) {
	//		index2 = i;
	//	}
	//	if (index1 != -1 && index2 != -1) {
	//		return;
	//	}
	//}
	//return;

	//【2】实现方式2
	index1 = -1;
	index2 = -1;
	//
	bool flag1 = 1, flag2 = 1;
	int index = 0;
	for (const int &element : vt) {
		if (flag1 && element == t1) {
			index1 = index;
			flag1 = 0;
		}
		if (flag2 && element == t2) {
			index2 = index;
			flag2 = 0;
		}
		if (!flag1 && !flag2) {
			return;
		}
		index++;
	}
	return;
}








//【版本1】单向链表存储子轮廓索引和兄弟轮廓索引，因为销毁有问题，存在一点内存泄露，待处理

//void Getcontours_runs::GetContoursByRuns(Mat& ImageThresh, vector<vector<cv::Point>>& contours, vector<double>& contlengths, vector<int>& ConnectLabel, vector<int>& FatherIndex, vector<vector<int>>& SonIndex, int offset_x, int offset_y) {
//
//
//	/////////////【0.清空结果】
//	//contours.clear();
//	//ConnectLabel.clear();
//	//FatherIndex.clear();
//	int ImageThreshRows_1 = ImageThresh.rows - 1;
//	int ImageThreshCols_1 = ImageThresh.cols - 1;
//
//	/////////////【1.预处理】
//	//[1]创建活动子轮廓数组           //定义一个用来遍历轮廓集合用的头指针
//	std::vector<ContourNew> ActiveContours;
//	vector<cv::Point> LeftPoints, RightPoints;
//	//
//	std::vector<int> activecontournow;
//	std::vector<int> ActiveContourIndexes;
//	//临时变量
//	int runstarttemp = 0;
//	cv::Point start_thisrun, end_thisrun;
//	int l_type, r_type;
//	vector<int>::iterator vt_iter;
//	int valuetemp, valuetemp1, valuetemp2;  //临时值
//	int firstfather___start, lastfather_end;
//	int start_now_sub1, end_now_add1;
//
//	/////////////【2.遍历全图获取图象上的全部游程】
//	/////////////【2.遍历全图获取图象上的全部游程】
//	std::vector<std::vector<RunLength>> runs(ImageThresh.rows);       //行数---该行的所有游程
//	//    
//	uchar graynow;
//	int flag;
//	for (int r = 0; r <= ImageThreshRows_1; r++) {
//		flag = 0;
//		//std::vector<RunLength> runs_thisrow;          //本行游程
//		//
//		uchar* ImageThresh_data_row = ImageThresh.ptr<uchar>(r);
//
//
//		//【2.1】计算当前行的游程
//		for (int c = 0; c <= ImageThreshCols_1; c++) {
//			graynow = ImageThresh_data_row[c];
//			//
//			//【情况0】
//			if (flag == 0 && graynow == 0) {
//				continue;
//			}
//			//【情况1】新的run的开始
//			if (flag == 0 && graynow != 0) {
//				runstarttemp = c;
//				flag = 1;
//			}
//			//【情况2】如果flag为1并且图像最后一列为1要结束当前run，并保存这个run
//			if (c == ImageThreshCols_1) {   //flag == 1 && 
//				//保存游程
//				runs[r].push_back(RunLength(runstarttemp, c, r));
//				flag = 0;
//				continue;
//			}
//			//【情况3】如果当前为0，结束一个run并保存
//			if (flag == 1 && graynow == 0) {
//				//保存游程
//				runs[r].push_back(RunLength(runstarttemp, c - 1, r));
//				flag = 0;
//				continue;
//			}
//
//		}
//	}
//
//	/////////////【3.分析上下两行之间的游程相互关系并生成轮廓】
//	std::vector<RunLength> runs_lastrow = {};
//	std::vector<RunLength> runs_thisrow = {};
//	std::vector<RunLength> runs_nextrow = runs[0];
//	int flagbreak = 0;
//	//
//	std::vector<int> index_intersectionwithlast;
//	std::vector<int> index_intersectionwithnext;
//	//
//	std::vector<int> index_intersectionwithnext___now;
//	std::vector<int> index_intersectionwithnext___last;
//
//	//
//	//【3.1】
//	int start_now, end_now;
//	int index_contour_left, index_contour_right;
//	std::vector<ContourNew>::iterator ActiveContours_temp, left, right;
//	int DoneCount = 0;
//	std::vector<int>::reverse_iterator r_iter;
//
//	//
//
////
//	for (int r = 0; r < ImageThresh.rows; r++) {
//		//【常用的临时变量抽取】
//		int rownum_last = r - 1;
//		int rownum_now = r;
//		int rownum_next = r + 1;
//		index_intersectionwithnext___last = index_intersectionwithnext___now;
//		index_intersectionwithnext___now.resize(runs_nextrow.size() * 2);
//		//【1】提取
//		//上一行
//		runs_lastrow = runs_thisrow;
//		auto runs_lastrow_begin = runs_lastrow.begin();
//		//本行
//		runs_thisrow = runs_nextrow;
//		//下一行
//		runs_nextrow.clear();
//		if (r + 1 >= 0 && r + 1 < runs.size()) {
//			runs_nextrow = runs[r + 1];
//		}
//		auto runs_nextrow_begin = runs_nextrow.begin();
//
//
//		//----------------------------------------------------------------------------------------------------------------------------------------------------//
//		//【2】遍历本行所有游程
//		for (int i = 0; i < runs_thisrow.size(); i++) {
//			//【2-0】【常用的临时变量抽取】
//			start_now = runs_thisrow[i].start;
//			end_now = runs_thisrow[i].end;
//			start_thisrun.x = start_now;
//			start_thisrun.y = rownum_now;
//			end_thisrun.x = end_now;
//			end_thisrun.y = rownum_now;
//			//
//			start_now_sub1 = start_now - 1;
//			end_now_add1 = end_now + 1;
//
//
//			//【2-1】找出上一行游程中与当前游程有交集的部分
//			index_intersectionwithlast.clear();
//			//[实现1]
//			int j = -1;
//			for (RunLength& element : runs_lastrow) {
//				j++;
//				if (element.end < start_now_sub1) {
//					continue;
//				}
//				else if (end_now_add1 < element.start) {
//					break;
//				}
//				else {
//					index_intersectionwithlast.push_back(j);
//				}
//			}
//
//
//
//
//
//			//[2]找出下一行与本行有交集的所有游程索引
//			index_intersectionwithnext.clear();
//			//[实现1]
//			flagbreak = 0;
//			j = -1;
//			for (RunLength& element : runs_nextrow) {
//				j++;
//				if (element.end < start_now_sub1) {
//					continue;
//				}
//				else if (end_now_add1 < element.start) {
//					break;
//				}
//				else {
//					index_intersectionwithnext.push_back(j);
//					flagbreak = 1;
//				}
//			}
//			if (flagbreak == 1) {
//				index_intersectionwithnext___now[i * 2] = (index_intersectionwithnext.front());
//				index_intersectionwithnext___now[i * 2 + 1] = (index_intersectionwithnext.back());   //index_intersectionwithnext.back()
//			}
//			else {
//				index_intersectionwithnext___now[i * 2] = -1;
//				index_intersectionwithnext___now[i * 2 + 1] = -1;
//			}
//
//
//
//
//
//
//
//
//			//[3]开始处理当前游程的轮廓关系
//			//[3-1]分叉联通
//			if (index_intersectionwithnext.size() > 1) {
//				//【!!!】分叉联通：父游程在子游程行中找到多个与其联通的游程
//				//【-------------------------------------------------创建内轮廓------------------------------------------------】
//				/*【子轮廓创建】*/
//				for (int j = 0; j < index_intersectionwithnext.size() - 1; j++) {
//					ContourNew contournew;
//					contournew.ContourLeft.Size = 0;
//					contournew.ContourLeft.insertBack__(runs_nextrow[index_intersectionwithnext[j]].runEnd);
//					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j]].end + 1, rownum_now);
//					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].start - 1, rownum_now);
//					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].runStart);
//					//
//					contournew.IndexBrother.Size = 0;
//					contournew.IndexSon.Size = 0;
//					//
//					contournew.IfActive = 1;
//					contournew.type = 0;               //定义为内轮廓
//					//
//					ActiveContourIndexes.push_back(ActiveContours.size());
//					activecontournow.push_back(ActiveContours.size());
//					//
//					LeftPoints.push_back(contournew.ContourLeft.tail->data);    //尾
//					RightPoints.push_back(contournew.ContourLeft.head->data);  //头
//					//
//					ActiveContours.push_back(contournew);
//				}
//			}
//
//
//
//			//[3-2]无父子轮廓(当前游程与上一行无交集)
//			if (index_intersectionwithlast.size() == 0) {
//				//【!!!】无父子轮廓：当前行未在上一行中中找到与其连通的游程
//					//【-------------------------------------------------创建外轮廓------------------------------------------------】
//				/*【子轮廓创建】*/
//				 //[1]创建一对外轮廓
//				ContourNew contournew;
//				contournew.ContourLeft.Size = 0;
//				contournew.ContourLeft.insertBack__(end_thisrun);
//				contournew.ContourLeft.insertBack(start_thisrun);
//				contournew.IfActive = 1;
//				contournew.type = 1;
//				//
//				contournew.IndexBrother.Size = 0;
//				contournew.IndexSon.Size = 0;
//				//
//				ActiveContourIndexes.push_back(ActiveContours.size());
//				activecontournow.push_back(ActiveContours.size());
//				//
//				LeftPoints.push_back(start_thisrun);    //尾
//				RightPoints.push_back(end_thisrun);     //头
//				//
//				ActiveContours.push_back(contournew);
//			}
//
//
//
//			//double start;
//			//start = static_cast<double>(getTickCount());
//
//
//
//
//
//			//[3-3]初始连通（当前游程第一个交集的上一行游程，也与本游程第一个交集）
//			if (index_intersectionwithlast.size() >= 1) {
//				valuetemp2 = index_intersectionwithlast[0];
//				if (index_intersectionwithnext___last[valuetemp2 * 2] == i) {
//					valuetemp = find_contour(LeftPoints, runs_lastrow[valuetemp2].runStart);
//					int valuetemp_1 = ActiveContourIndexes[valuetemp];
//					firstfather___start = runs_lastrow[valuetemp2].start;
//					//
//					if (firstfather___start - start_now >= 2) {
//						ActiveContours[valuetemp_1].ContourLeft.insertBack(firstfather___start - 1, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
//					}
//					else if (firstfather___start - start_now <= -2) {
//						ActiveContours[valuetemp_1].ContourLeft.insertBack(firstfather___start + 1, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
//					}
//					else {
//						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
//					}
//					//
//					activecontournow.push_back(valuetemp_1);
//					//
//					LeftPoints[valuetemp] = start_thisrun;
//				}
//			}
//
//
//			//timeins1 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
//			//start = static_cast<double>(getTickCount());
//
//
//
//			//[3-4]交汇连通（当前游程与上一行有多个交集）
//			if (index_intersectionwithlast.size() > 1) {
//				//【!!!】交汇连通：当前行在上一行行中找到多个与其连通的游程
//				//当前数组下可能存在多组交汇连通
//				for (int a = 0; a < index_intersectionwithlast.size() - 1; a++) {
//					/*【子轮廓联结】*/
//					//[1]计算父游程1和父游程2
//
//					//[2]找到当前交汇连通对应的左轮廓和右轮廓
//					index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, runs_lastrow[index_intersectionwithlast[a + 1]].runStart)];
//					ActiveContours[index_contour_left].ContourLeft.insertBack(runs_lastrow[index_intersectionwithlast[a + 1]].start - 1, rownum_now);
//
//					index_contour_right = ActiveContourIndexes[find_contour(RightPoints, runs_lastrow[index_intersectionwithlast[a]].runEnd)];
//					ActiveContours[index_contour_right].ContourLeft.insertFront(runs_lastrow[index_intersectionwithlast[a]].end + 1, rownum_now);
//
//
//					//[3]分析指向关系
//					if (index_contour_left == index_contour_right) {
//						//互相指向
//						//【------------------------------------------------内轮廓完结------------------------------------------------】
//						left = ActiveContours.begin() + index_contour_left;
//						left->IfActive = 0;
//						left->type = 0;
//						//
//						DoneCount++;
//						//
//						valuetemp = find_int(ActiveContourIndexes, index_contour_left);
//						if (valuetemp != -1) {
//							LeftPoints.erase(LeftPoints.begin() + valuetemp);
//							RightPoints.erase(RightPoints.begin() + valuetemp);
//							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
//						}
//						//当前的最后一个活动子轮廓
//						flag = 0;
//						if (activecontournow.size() > 0) {
//							ActiveContours_temp = ActiveContours.begin();
//							for (r_iter = activecontournow.rbegin(); r_iter != activecontournow.rend(); r_iter++) {
//								if ((ActiveContours_temp + *r_iter)->IfActive==1) {
//									activecontournow.erase(r_iter.base(), activecontournow.end());
//									flag = 1;
//									break;
//
//								}
//							}
//							if (flag == 1) {
//								ActiveContours_temp = ActiveContours_temp + activecontournow.back();
//								if (ActiveContours_temp->type == 1) {
//									ActiveContours_temp->IndexSon.insertBack(index_contour_left);
//									ActiveContours_temp->IndexSon.insertBack(left->IndexBrother);
//									//
//									left->IndexBrother.head = nullptr;
//								}
//								else {
//									ActiveContours_temp->IndexBrother.insertBack(index_contour_left);
//									ActiveContours_temp->IndexBrother.insertBack(left->IndexBrother);
//									//
//									left->IndexBrother.head = nullptr;
//								}
//							}
//						}
//					}
//					else {
//						//【-------------------------------------------------轮廓连接合并------------------------------------------------】
//						//不互相指向
//						//[0]
//						left = ActiveContours.begin() + index_contour_left;
//						right = ActiveContours.begin() + index_contour_right;
//						//[1]处理轮廓点集
//						left->ContourLeft.insertBack(right->ContourLeft);
//						right->ContourLeft.head = nullptr;
//						//[2]处理轮廓包含关系
//						l_type = left->type;
//						r_type = right->type;
//						if (l_type == r_type) {
//							//[1]两不同的外子轮廓联结，左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟
//
//							left->IndexSon.insertBack(right->IndexSon);
//							left->IndexBrother.insertBack(right->IndexBrother);
//							right->IndexSon.head = nullptr;
//							right->IndexBrother.head = nullptr;
//
//						}
//						else if (r_type == 1) {
//							//[2]左轮廓的儿子成为右轮廓的兄弟，左轮廓的兄弟成为右轮廓的儿子
//
//							left->IndexSon.insertBack(right->IndexBrother);
//							left->IndexBrother.insertBack(right->IndexSon);
//							//
//							right->IndexSon.head = nullptr;
//							right->IndexBrother.head = nullptr;
//
//						}
//						else {
//							//[3]左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟，右轮廓的type值变为00
//							left->IndexSon.insertBack(right->IndexSon);
//							left->IndexBrother.insertBack(right->IndexBrother);
//							//
//							right->IndexSon.head = nullptr;
//							right->IndexBrother.head = nullptr;
//							//
//							left->type = 0;
//						}
//						//[3]
//						right->IfActive = -1;
//						//
//						find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
//						//
//						LeftPoints[valuetemp] = (left->ContourLeft.tail->data);
//						//
//						if (valuetemp1 != -1) {
//							LeftPoints.erase(LeftPoints.begin() + valuetemp1);
//							RightPoints.erase(RightPoints.begin() + valuetemp1);
//							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);
//
//						}
//
//
//					}
//
//				}
//			}
//
//
//			//timeins2 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
//			//start = static_cast<double>(getTickCount());
//
//
//
//			//[3-5]终止连通（当前游程最后一个交集的上一行游程，也与本游程最后一个交集）
//			if (index_intersectionwithlast.size() >= 1) {
//				valuetemp2 = index_intersectionwithlast.back();
//				if (index_intersectionwithnext___last[valuetemp2 * 2 + 1] == i) {
//					valuetemp = find_contour(RightPoints, runs_lastrow[valuetemp2].runEnd);
//					int valuetemp_1 = ActiveContourIndexes[valuetemp];
//					//
//					lastfather_end = runs_lastrow[valuetemp2].end;   //当前游程的最后一个父游程
//					if (lastfather_end - end_now >= 2) {
//						ActiveContours[valuetemp_1].ContourLeft.insertFront(lastfather_end - 1, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
//					}
//					else if (lastfather_end - end_now <= -2) {
//						ActiveContours[valuetemp_1].ContourLeft.insertFront(lastfather_end + 1, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
//					}
//					else {
//						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
//
//					}
//					//
//					activecontournow.push_back(valuetemp_1);
//					//
//					RightPoints[valuetemp] = end_thisrun;
//				}
//
//			}
//
//
//
//			//timeins3 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
//			//start = static_cast<double>(getTickCount());
//
//
//
//
//			//[3-6]无子父轮廓（当前游程与下一行游程无交集）
//			if (index_intersectionwithnext.size() == 0) {
//				/*【子轮廓联结】*/
//
//				//[2]找到p_left和p_right对应的轮廓索引
//				index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, start_thisrun)];
//				index_contour_right = ActiveContourIndexes[find_contour(RightPoints, end_thisrun)];
//
//
//				//[3]分析指向关系
//				if (index_contour_left == index_contour_right) {
//					//互相指向
//					//【-------------------------------------------------外轮廓完结------------------------------------------------】
//					left = ActiveContours.begin() + index_contour_left;
//					left->IfActive = 0;
//					left->type = 1;
//					//
//					DoneCount++;
//					//
//					valuetemp = find_int(ActiveContourIndexes, index_contour_left);
//					if (valuetemp != -1) {
//						LeftPoints.erase(LeftPoints.begin() + valuetemp);
//						RightPoints.erase(RightPoints.begin() + valuetemp);
//						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
//					}
//					//当前的最后一个活动子轮廓
//					flag = 0;
//					if (activecontournow.size() > 0) {
//						ActiveContours_temp = ActiveContours.begin();
//						for (r_iter = activecontournow.rbegin(); r_iter != activecontournow.rend(); r_iter++) {
//							if ((ActiveContours_temp + *r_iter)->IfActive==1) {
//								activecontournow.erase(r_iter.base(), activecontournow.end());
//								flag = 1;
//								break;
//
//							}
//						}
//						if (flag == 1) {
//							ActiveContours_temp = ActiveContours_temp + activecontournow.back();
//							if (ActiveContours_temp->type == 1) {
//								ActiveContours_temp->IndexBrother.insertBack(index_contour_left);
//								ActiveContours_temp->IndexBrother.insertBack(left->IndexBrother);
//								//
//								left->IndexBrother.head = nullptr;
//
//							}
//							else {
//								ActiveContours_temp->IndexSon.insertBack(index_contour_left);
//								ActiveContours_temp->IndexSon.insertBack(left->IndexBrother);
//								//
//								left->IndexBrother.head = nullptr;
//							}
//						}
//					}
//
//				}
//				else {
//					//【-------------------------------------------------轮廓连接合并------------------------------------------------】
//					//不互相指向(将左轮廓并入右轮廓)
//					left = ActiveContours.begin() + index_contour_left;
//					right = ActiveContours.begin() + index_contour_right;
//					//[1]处理轮廓
//					left->ContourLeft.insertBack(right->ContourLeft);
//					right->ContourLeft.head = nullptr;
//					//[2]处理包含关系
//					l_type = left->type;
//					r_type = right->type;
//					if (l_type == r_type) {
//						//[1]两不同的内子轮廓联结，左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟
//
//						left->IndexSon.insertBack(right->IndexSon);
//						left->IndexBrother.insertBack(right->IndexBrother);
//						//
//						right->IndexSon.head = nullptr;
//						right->IndexBrother.head = nullptr;
//
//					}
//					else if (r_type == 0) {
//						//[2]左轮廓的儿子成为右轮廓的兄弟，左轮廓的兄弟成为右轮廓的儿子
//						left->IndexBrother.insertBack(right->IndexSon);
//						left->IndexSon.insertBack(right->IndexBrother);
//						//
//						right->IndexSon.head = nullptr;
//						right->IndexBrother.head = nullptr;
//					}
//
//					else {   //if (r_type == 0 && l_type == 1)
//						////[3]左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟，右轮廓的type值变为1
//
//						left->IndexSon.insertBack(right->IndexSon);
//						left->IndexBrother.insertBack(right->IndexBrother);
//						//
//						right->IndexSon.head = nullptr;
//						right->IndexBrother.head = nullptr;
//						left->type = 1;
//					}
//					//[3]
//					right->IfActive = -1;
//					//right->clear();
//					//更新轮廓端点列表index_contour_right
//					find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
//					LeftPoints[valuetemp] = (left->ContourLeft.tail->data);
//					//index_contour_left从活动轮廓索引中去除
//					if (valuetemp1 != -1) {
//						LeftPoints.erase(LeftPoints.begin() + valuetemp1);
//						RightPoints.erase(RightPoints.begin() + valuetemp1);
//						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);
//					}
//
//				}
//			}
//
//
//
//
//			//timeins4 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
//			//start = static_cast<double>(getTickCount());
//		}
//	}
//
//	cv::Point offset = cv::Point(offset_x, offset_y);
//
//	/////////////【4.整理最终的轮廓结果】
//	contours = vector<vector<cv::Point>>(DoneCount);
//	ConnectLabel = vector<int>(DoneCount);
//	SonIndex = vector<vector<int>>(DoneCount);
//	FatherIndex = vector<int>(DoneCount, -1);
//
//	//[1创建索引对照表（原始轮廓列表中的indexori对应结果轮廓中的索引）
//	vector<int> LabelMap_ori_to_now(ActiveContours.size(), -1);
//	valuetemp = 0;
//	valuetemp1 = ActiveContours.size();
//	for (int i = 0; i < valuetemp1; i++) {
//		if (ActiveContours[i].IfActive != -1) {
//			LabelMap_ori_to_now[i] = valuetemp;
//			valuetemp++;
//		}
//	}
//
//	//[2]整理contours和ConnectLabel
//	//[3]临时变量
//	vector<cv::Point> currectcontour;
//	vector<int> currectindex;
//	Nodecontour* current = nullptr;
//	Nodecontour* current_next = nullptr;
//	NodeInt* currentint = nullptr;
//	NodeInt* currentint_next = nullptr;
//	int b;
//	int j;
//	valuetemp = -1;
//	int indextemp = 0;
//	for (ContourNew&element : ActiveContours) {
//		valuetemp++;
//		//[2-1]
//		if (element.IfActive == -1) {
//			element.IndexBrother.releaseIndexessLinkedList();
//			element.IndexSon.releaseIndexessLinkedList();
//			element.ContourLeft.releaseContoursLinkedList();
//			continue;
//		}
//		//[2-2]
//		//实现1
//		b = element.ContourLeft.Size;
//		contours[indextemp].resize(b);
//		//current = element.ContourLeft.head;
//		//for (j = 0; j < b; j++) {
//		//	if (current) {
//		//		contours[indextemp][j] = current->data + offset;    //current->data
//		//		//current = current->next;
//		//		current_next = current->next;
//		//		delete current;
//		//		current = current_next;
//		//	}
//		//}
//		//实现2
//		j = 0;
//		while (element.ContourLeft.head) {
//			contours[indextemp][j] = element.ContourLeft.head->data + offset;
//			//
//			Nodecontour* temp = element.ContourLeft.head;
//			element.ContourLeft.head = temp->next;
//			element.ContourLeft.Size--;
//			if (temp->prev) {
//				temp->prev = nullptr;
//			}
//			delete temp;
//			temp = nullptr;
//			j++;
//		}
//
//		//
//		if (contours[indextemp].size() > 1 && contours[indextemp].back() == contours[indextemp].front()) {
//			contours[indextemp].pop_back();
//		}
//		ConnectLabel[indextemp] = element.type;
//		//[4]其他中间结果赋值
//		b = element.IndexSon.Size;
//		SonIndex[indextemp].resize(b);
//		//实现1
//		//currentint = element.IndexSon.head;
//		//for (j = 0; j < b; j++) {
//		//	if (currentint) {
//		//		FatherIndex[LabelMap_ori_to_now[currentint->data]] = indextemp;
//		//		SonIndex[indextemp][j] = LabelMap_ori_to_now[currentint->data];
//		//		//currentint = currentint->next;
//		//		////
//		//		currentint_next = currentint->next;
//		//		delete currentint;
//		//		currentint = currentint_next;
//		//	}
//		//}
//		//实现2
//		j = 0;
//		while (element.IndexSon.head) {
//			FatherIndex[LabelMap_ori_to_now[currentint->data]] = indextemp;
//			SonIndex[indextemp][j] = LabelMap_ori_to_now[currentint->data];
//			//
//			NodeInt* temp = element.IndexSon.head;
//			element.IndexSon.head = temp->next;
//			element.IndexSon.Size--;
//			delete temp;
//			temp = nullptr;
//			j++;
//		}
//
//
//		//
//		element.IndexBrother.releaseIndexessLinkedList();
//		//element.IndexSon.releaseIndexessLinkedList();
//		//element.ContourLeft.releaseContoursLinkedList();
//		indextemp++;
//	}
//
//
//	contlengths.clear();
//	for (int i = 0; i < contours.size(); i++) {
//		double contlengthtmpt = 0;
//		for (int j = 0; j < contours[i].size() - 1; j++) {
//			float dx = contours[i][j + 1].x - contours[i][j].x, dy = contours[i][j + 1].y - contours[i][j].y;
//			contlengthtmpt += std::sqrt(dx*dx + dy * dy);
//		}
//		contlengths.push_back(contlengthtmpt);
//	}
//
//
//
//	return;
//}





//【版本2】vector存储子轮廓索引和兄弟轮廓索引，不泄露内存

void Getcontours_runs::GetContoursByRuns(Mat& ImageThresh, vector<vector<cv::Point>>& contours, vector<double>& contlengths, vector<int>& ConnectLabel, vector<int>& FatherIndex, vector<vector<int>>& SonIndex, int offset_x, int offset_y) {


	/////////////【0.清空结果】
	//contours.clear();
	//ConnectLabel.clear();
	//FatherIndex.clear();
	int ImageThreshRows_1 = ImageThresh.rows - 1;
	int ImageThreshCols_1 = ImageThresh.cols - 1;

	/////////////【1.预处理】
	//[1]创建活动子轮廓数组           //定义一个用来遍历轮廓集合用的头指针
	std::vector<ContourNew> ActiveContours;
	vector<cv::Point> LeftPoints, RightPoints;
	//
	std::vector<int> activecontournow;
	std::vector<int> ActiveContourIndexes;
	//临时变量
	int runstarttemp = 0;
	cv::Point start_thisrun, end_thisrun;
	int l_type, r_type;
	vector<int>::iterator vt_iter;
	int valuetemp, valuetemp1, valuetemp2;  //临时值
	int firstfather___start, lastfather_end;
	int start_now_sub1, end_now_add1;

	/////////////【2.遍历全图获取图象上的全部游程】
	/////////////【2.遍历全图获取图象上的全部游程】
	std::vector<std::vector<RunLength>> runs(ImageThresh.rows);       //行数---该行的所有游程
	//    
	uchar graynow;
	int flag;
	for (int r = 0; r <= ImageThreshRows_1; r++) {
		flag = 0;
		//std::vector<RunLength> runs_thisrow;          //本行游程
		//
		uchar* ImageThresh_data_row = ImageThresh.ptr<uchar>(r);


		//【2.1】计算当前行的游程
		for (int c = 0; c <= ImageThreshCols_1; c++) {
			graynow = ImageThresh_data_row[c];
			//
			//【情况0】
			if (flag == 0 && graynow == 0) {
				continue;
			}
			//【情况1】新的run的开始
			if (flag == 0 && graynow != 0) {
				runstarttemp = c;
				flag = 1;
			}
			//【情况2】如果flag为1并且图像最后一列为1要结束当前run，并保存这个run
			if (c == ImageThreshCols_1) {   //flag == 1 && 
				//保存游程
				runs[r].push_back(RunLength(runstarttemp, c, r));
				flag = 0;
				continue;
			}
			//【情况3】如果当前为0，结束一个run并保存
			if (flag == 1 && graynow == 0) {
				//保存游程
				runs[r].push_back(RunLength(runstarttemp, c - 1, r));
				flag = 0;
				continue;
			}

		}
	}

	/////////////【3.分析上下两行之间的游程相互关系并生成轮廓】
	std::vector<RunLength> runs_lastrow = {};
	std::vector<RunLength> runs_thisrow = {};
	std::vector<RunLength> runs_nextrow = runs[0];
	int flagbreak = 0;
	//
	std::vector<int> index_intersectionwithlast;
	std::vector<int> index_intersectionwithnext;
	//
	std::vector<int> index_intersectionwithnext___now;
	std::vector<int> index_intersectionwithnext___last;

	//
	//【3.1】
	int start_now, end_now;
	int index_contour_left, index_contour_right;
	std::vector<ContourNew>::iterator ActiveContours_temp, left, right;
	int DoneCount = 0;
	std::vector<int>::reverse_iterator r_iter;

	//

//
	for (int r = 0; r < ImageThresh.rows; r++) {
		//【常用的临时变量抽取】
		int rownum_last = r - 1;
		int rownum_now = r;
		int rownum_next = r + 1;
		index_intersectionwithnext___last = index_intersectionwithnext___now;
		index_intersectionwithnext___now.resize(runs_nextrow.size() * 2);
		//【1】提取
		//上一行
		runs_lastrow = runs_thisrow;
		auto runs_lastrow_begin = runs_lastrow.begin();
		//本行
		runs_thisrow = runs_nextrow;
		//下一行
		runs_nextrow.clear();
		if (r + 1 >= 0 && r + 1 < runs.size()) {
			runs_nextrow = runs[r + 1];
		}
		auto runs_nextrow_begin = runs_nextrow.begin();


		//----------------------------------------------------------------------------------------------------------------------------------------------------//
		//【2】遍历本行所有游程
		for (int i = 0; i < runs_thisrow.size(); i++) {
			//【2-0】【常用的临时变量抽取】
			start_now = runs_thisrow[i].start;
			end_now = runs_thisrow[i].end;
			start_thisrun.x = start_now;
			start_thisrun.y = rownum_now;
			end_thisrun.x = end_now;
			end_thisrun.y = rownum_now;
			//
			start_now_sub1 = start_now - 1;
			end_now_add1 = end_now + 1;


			//【2-1】找出上一行游程中与当前游程有交集的部分
			index_intersectionwithlast.clear();
			//[实现1]
			int j = -1;
			for (RunLength& element : runs_lastrow) {
				j++;
				if (element.end < start_now_sub1) {
					continue;
				}
				else if (end_now_add1 < element.start) {
					break;
				}
				else {
					index_intersectionwithlast.push_back(j);
				}
			}





			//[2]找出下一行与本行有交集的所有游程索引
			index_intersectionwithnext.clear();
			//[实现1]
			flagbreak = 0;
			j = -1;
			for (RunLength& element : runs_nextrow) {
				j++;
				if (element.end < start_now_sub1) {
					continue;
				}
				else if (end_now_add1 < element.start) {
					break;
				}
				else {
					index_intersectionwithnext.push_back(j);
					flagbreak = 1;
				}
			}
			if (flagbreak == 1) {
				index_intersectionwithnext___now[i * 2] = (index_intersectionwithnext.front());
				index_intersectionwithnext___now[i * 2 + 1] = (index_intersectionwithnext.back());   //index_intersectionwithnext.back()
			}
			else {
				index_intersectionwithnext___now[i * 2] = -1;
				index_intersectionwithnext___now[i * 2 + 1] = -1;
			}








			//[3]开始处理当前游程的轮廓关系
			//[3-1]分叉联通
			if (index_intersectionwithnext.size() > 1) {
				//【!!!】分叉联通：父游程在子游程行中找到多个与其联通的游程
				//【-------------------------------------------------创建内轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				for (int j = 0; j < index_intersectionwithnext.size() - 1; j++) {
					ContourNew contournew;
					contournew.ContourLeft.Size = 0;
					contournew.ContourLeft.insertBack__(runs_nextrow[index_intersectionwithnext[j]].runEnd);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j]].end + 1, rownum_now);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].start - 1, rownum_now);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].runStart);
					//
					//contournew.IndexBrother.Size = 0;
					//contournew.IndexSon.Size = 0;
					//
					contournew.IfActive = 1;
					contournew.type = 0;               //定义为内轮廓
					//
					ActiveContourIndexes.push_back(ActiveContours.size());
					activecontournow.push_back(ActiveContours.size());
					//
					LeftPoints.push_back(contournew.ContourLeft.tail->data);    //尾
					RightPoints.push_back(contournew.ContourLeft.head->data);  //头
					//
					ActiveContours.push_back(contournew);
				}
			}



			//[3-2]无父子轮廓(当前游程与上一行无交集)
			if (index_intersectionwithlast.size() == 0) {
				//【!!!】无父子轮廓：当前行未在上一行中中找到与其连通的游程
					//【-------------------------------------------------创建外轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				 //[1]创建一对外轮廓
				ContourNew contournew;
				contournew.ContourLeft.Size = 0;
				contournew.ContourLeft.insertBack__(end_thisrun);
				contournew.ContourLeft.insertBack(start_thisrun);
				contournew.IfActive = 1;
				contournew.type = 1;
				//
				//contournew.IndexBrother.Size = 0;
				//contournew.IndexSon.Size = 0;
				//
				ActiveContourIndexes.push_back(ActiveContours.size());
				activecontournow.push_back(ActiveContours.size());
				//
				LeftPoints.push_back(start_thisrun);    //尾
				RightPoints.push_back(end_thisrun);     //头
				//
				ActiveContours.push_back(contournew);
			}



			//double start;
			//start = static_cast<double>(getTickCount());





			//[3-3]初始连通（当前游程第一个交集的上一行游程，也与本游程第一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast[0];
				if (index_intersectionwithnext___last[valuetemp2 * 2] == i) {
					valuetemp = find_contour(LeftPoints, runs_lastrow[valuetemp2].runStart);
					int valuetemp_1 = ActiveContourIndexes[valuetemp];
					firstfather___start = runs_lastrow[valuetemp2].start;
					//
					if (firstfather___start - start_now >= 2) {
						ActiveContours[valuetemp_1].ContourLeft.insertBack(firstfather___start - 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
					}
					else if (firstfather___start - start_now <= -2) {
						ActiveContours[valuetemp_1].ContourLeft.insertBack(firstfather___start + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
					}
					//
					activecontournow.push_back(valuetemp_1);
					//
					LeftPoints[valuetemp] = start_thisrun;
				}
			}


			//timeins1 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
			//start = static_cast<double>(getTickCount());



			//[3-4]交汇连通（当前游程与上一行有多个交集）
			if (index_intersectionwithlast.size() > 1) {
				//【!!!】交汇连通：当前行在上一行行中找到多个与其连通的游程
				//当前数组下可能存在多组交汇连通
				for (int a = 0; a < index_intersectionwithlast.size() - 1; a++) {
					/*【子轮廓联结】*/
					//[1]计算父游程1和父游程2

					//[2]找到当前交汇连通对应的左轮廓和右轮廓
					index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, runs_lastrow[index_intersectionwithlast[a + 1]].runStart)];
					ActiveContours[index_contour_left].ContourLeft.insertBack(runs_lastrow[index_intersectionwithlast[a + 1]].start - 1, rownum_now);

					index_contour_right = ActiveContourIndexes[find_contour(RightPoints, runs_lastrow[index_intersectionwithlast[a]].runEnd)];
					ActiveContours[index_contour_right].ContourLeft.insertFront(runs_lastrow[index_intersectionwithlast[a]].end + 1, rownum_now);


					//[3]分析指向关系
					if (index_contour_left == index_contour_right) {
						//互相指向
						//【------------------------------------------------内轮廓完结------------------------------------------------】
						left = ActiveContours.begin() + index_contour_left;
						left->IfActive = 0;
						left->type = 0;
						//
						DoneCount++;
						//
						valuetemp = find_int(ActiveContourIndexes, index_contour_left);
						if (valuetemp != -1) {
							LeftPoints.erase(LeftPoints.begin() + valuetemp);
							RightPoints.erase(RightPoints.begin() + valuetemp);
							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
						}
						//当前的最后一个活动子轮廓
						flag = 0;
						if (activecontournow.size() > 0) {
							ActiveContours_temp = ActiveContours.begin();
							for (r_iter = activecontournow.rbegin(); r_iter != activecontournow.rend(); r_iter++) {
								if ((ActiveContours_temp + *r_iter)->IfActive==1) {
									activecontournow.erase(r_iter.base(), activecontournow.end());
									flag = 1;
									break;

								}
							}
							if (flag == 1) {
								ActiveContours_temp = ActiveContours_temp + activecontournow.back();
								if (ActiveContours_temp->type == 1) {
									ActiveContours_temp->IndexSon.push_back(index_contour_left);
									ActiveContours_temp->IndexSon.insert(ActiveContours_temp->IndexSon.end(), left->IndexBrother.begin(), left->IndexBrother.end());
									//
								}
								else {
									ActiveContours_temp->IndexBrother.push_back(index_contour_left);
									ActiveContours_temp->IndexBrother.insert(ActiveContours_temp->IndexBrother.end(), left->IndexBrother.begin(), left->IndexBrother.end());
									//
								}
							}
						}
					}
					else {
						//【-------------------------------------------------轮廓连接合并------------------------------------------------】
						//不互相指向
						//[0]
						left = ActiveContours.begin() + index_contour_left;
						right = ActiveContours.begin() + index_contour_right;
						//[1]处理轮廓点集
						left->ContourLeft.insertBack(right->ContourLeft);
						right->ContourLeft.head = nullptr;
						//[2]处理轮廓包含关系
						l_type = left->type;
						r_type = right->type;
						if (l_type == r_type) {
							//[1]两不同的外子轮廓联结，左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟

							left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());

						}
						else if (r_type == 1) {
							//[2]左轮廓的儿子成为右轮廓的兄弟，左轮廓的兄弟成为右轮廓的儿子

							left->IndexSon.insert(left->IndexSon.end(), right->IndexBrother.begin(), right->IndexBrother.end());
							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexSon.begin(), right->IndexSon.end());
							//

						}
						else {
							//[3]左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟，右轮廓的type值变为00
							left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
							//
							//
							left->type = 0;
						}
						//[3]
						right->IfActive = -1;
						//
						find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
						//
						LeftPoints[valuetemp] = (left->ContourLeft.tail->data);
						//
						if (valuetemp1 != -1) {
							LeftPoints.erase(LeftPoints.begin() + valuetemp1);
							RightPoints.erase(RightPoints.begin() + valuetemp1);
							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);

						}


					}

				}
			}


			//timeins2 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
			//start = static_cast<double>(getTickCount());



			//[3-5]终止连通（当前游程最后一个交集的上一行游程，也与本游程最后一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast.back();
				if (index_intersectionwithnext___last[valuetemp2 * 2 + 1] == i) {
					valuetemp = find_contour(RightPoints, runs_lastrow[valuetemp2].runEnd);
					int valuetemp_1 = ActiveContourIndexes[valuetemp];
					//
					lastfather_end = runs_lastrow[valuetemp2].end;   //当前游程的最后一个父游程
					if (lastfather_end - end_now >= 2) {
						ActiveContours[valuetemp_1].ContourLeft.insertFront(lastfather_end - 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
					}
					else if (lastfather_end - end_now <= -2) {
						ActiveContours[valuetemp_1].ContourLeft.insertFront(lastfather_end + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);

					}
					//
					activecontournow.push_back(valuetemp_1);
					//
					RightPoints[valuetemp] = end_thisrun;
				}

			}



			//timeins3 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
			//start = static_cast<double>(getTickCount());




			//[3-6]无子父轮廓（当前游程与下一行游程无交集）
			if (index_intersectionwithnext.size() == 0) {
				/*【子轮廓联结】*/

				//[2]找到p_left和p_right对应的轮廓索引
				index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, start_thisrun)];
				index_contour_right = ActiveContourIndexes[find_contour(RightPoints, end_thisrun)];


				//[3]分析指向关系
				if (index_contour_left == index_contour_right) {
					//互相指向
					//【-------------------------------------------------外轮廓完结------------------------------------------------】
					left = ActiveContours.begin() + index_contour_left;
					left->IfActive = 0;
					left->type = 1;
					//
					DoneCount++;
					//
					valuetemp = find_int(ActiveContourIndexes, index_contour_left);
					if (valuetemp != -1) {
						LeftPoints.erase(LeftPoints.begin() + valuetemp);
						RightPoints.erase(RightPoints.begin() + valuetemp);
						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
					}
					//当前的最后一个活动子轮廓
					flag = 0;
					if (activecontournow.size() > 0) {
						ActiveContours_temp = ActiveContours.begin();
						for (r_iter = activecontournow.rbegin(); r_iter != activecontournow.rend(); r_iter++) {
							if ((ActiveContours_temp + *r_iter)->IfActive == 1) {
								activecontournow.erase(r_iter.base(), activecontournow.end());
								flag = 1;
								break;

							}
						}
						if (flag == 1) {
							ActiveContours_temp = ActiveContours_temp + activecontournow.back();
							if (ActiveContours_temp->type == 1) {
								ActiveContours_temp->IndexBrother.push_back(index_contour_left);
								ActiveContours_temp->IndexBrother.insert(ActiveContours_temp->IndexBrother.end(), left->IndexBrother.begin(), left->IndexBrother.end());
								//

							}
							else {
								ActiveContours_temp->IndexSon.push_back(index_contour_left);
								ActiveContours_temp->IndexSon.insert(ActiveContours_temp->IndexSon.end(), left->IndexBrother.begin(), left->IndexBrother.end());
								//
							}
						}
					}

				}
				else {
					//【-------------------------------------------------轮廓连接合并------------------------------------------------】
					//不互相指向(将左轮廓并入右轮廓)
					left = ActiveContours.begin() + index_contour_left;
					right = ActiveContours.begin() + index_contour_right;
					//[1]处理轮廓
					left->ContourLeft.insertBack(right->ContourLeft);
					right->ContourLeft.head = nullptr;
					//[2]处理包含关系
					l_type = left->type;
					r_type = right->type;
					if (l_type == r_type) {
						//[1]两不同的内子轮廓联结，左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟

						left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
						left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
						//

					}
					else if (r_type == 0) {
						//[2]左轮廓的儿子成为右轮廓的兄弟，左轮廓的兄弟成为右轮廓的儿子
						left->IndexBrother.insert(left->IndexBrother.end(), right->IndexSon.begin(), right->IndexSon.end());
						left->IndexSon.insert(left->IndexSon.end(), right->IndexBrother.begin(), right->IndexBrother.end());
						//
					}

					else {   //if (r_type == 0 && l_type == 1)
						////[3]左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟，右轮廓的type值变为1

						left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
						left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
						//
						left->type = 1;
					}
					//[3]
					right->IfActive = -1;
					//right->clear();
					//更新轮廓端点列表index_contour_right
					find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
					LeftPoints[valuetemp] = (left->ContourLeft.tail->data);
					//index_contour_left从活动轮廓索引中去除
					if (valuetemp1 != -1) {
						LeftPoints.erase(LeftPoints.begin() + valuetemp1);
						RightPoints.erase(RightPoints.begin() + valuetemp1);
						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);
					}

				}
			}




			//timeins4 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
			//start = static_cast<double>(getTickCount());
		}
	}

	cv::Point offset = cv::Point(offset_x, offset_y);

	/////////////【4.整理最终的轮廓结果】
	contours = vector<vector<cv::Point>>(DoneCount);
	ConnectLabel = vector<int>(DoneCount);
	SonIndex = vector<vector<int>>(DoneCount);
	FatherIndex = vector<int>(DoneCount, -1);

	//[1创建索引对照表（原始轮廓列表中的indexori对应结果轮廓中的索引）
	vector<int> LabelMap_ori_to_now(ActiveContours.size(), -1);
	valuetemp = 0;
	valuetemp1 = ActiveContours.size();
	for (int i = 0; i < valuetemp1; i++) {
		if (ActiveContours[i].IfActive != -1) {
			LabelMap_ori_to_now[i] = valuetemp;
			valuetemp++;
		}
	}

	//[2]整理contours和ConnectLabel
	//[3]临时变量
	vector<cv::Point> currectcontour;
	vector<int> currectindex;
	Nodecontour* current = nullptr;
	Nodecontour* current_next = nullptr;
	NodeInt* currentint = nullptr;
	NodeInt* currentint_next = nullptr;
	int b;
	int j;
	valuetemp = -1;
	int indextemp = 0;
	for (ContourNew&element : ActiveContours) {
		valuetemp++;
		//[2-1]
		if (element.IfActive == -1) {
			//element.IndexBrother.releaseIndexessLinkedList();
			//element.IndexSon.releaseIndexessLinkedList();
			element.ContourLeft.releaseContoursLinkedList();
			continue;
		}
		//[2-2]
		//实现1
		b = element.ContourLeft.Size;
		contours[indextemp].resize(b);
		//current = element.ContourLeft.head;
		//for (j = 0; j < b; j++) {
		//	if (current) {
		//		contours[indextemp][j] = current->data + offset;    //current->data
		//		//current = current->next;
		//		current_next = current->next;
		//		delete current;
		//		current = current_next;
		//	}
		//}
		//实现2
		j = 0;
		while (element.ContourLeft.head) {
			contours[indextemp][j] = element.ContourLeft.head->data + offset;
			//
			Nodecontour* temp = element.ContourLeft.head;
			element.ContourLeft.head = temp->next;
			element.ContourLeft.Size--;
			if (temp->prev) {
				temp->prev = nullptr;
			}
			delete temp;
			temp = nullptr;
			j++;
		}

		//
		if (contours[indextemp].size() > 1 && contours[indextemp].back() == contours[indextemp].front()) {
			contours[indextemp].pop_back();
		}
		ConnectLabel[indextemp] = element.type;
		//[4]其他中间结果赋值
		//b = element.IndexSon.Size;

		//实现1
		//SonIndex[indextemp].resize(b);
		//currentint = element.IndexSon.head;
		//for (j = 0; j < b; j++) {
		//	if (currentint) {
		//		FatherIndex[LabelMap_ori_to_now[currentint->data]] = indextemp;
		//		SonIndex[indextemp][j] = LabelMap_ori_to_now[currentint->data];
		//		//currentint = currentint->next;
		//		////
		//		currentint_next = currentint->next;
		//		delete currentint;
		//		currentint = currentint_next;
		//	}
		//}
		//实现2
		//while (element.IndexSon.head) {
		//	FatherIndex[LabelMap_ori_to_now[element.IndexSon.head->data]] = indextemp;
		//	SonIndex[indextemp].push_back(LabelMap_ori_to_now[element.IndexSon.head->data]);
		//	//
		//	NodeInt* temp = element.IndexSon.head;
		//	element.IndexSon.head = temp->next;
		//	element.IndexSon.Size--;
		//	delete temp;
		//	temp = nullptr;
		//}
		for (int&element1 : element.IndexSon) {
			FatherIndex[LabelMap_ori_to_now[element1]] = indextemp;
			SonIndex[indextemp].push_back(LabelMap_ori_to_now[element1]);
		}

		//
		//element.IndexBrother.releaseIndexessLinkedList();
		indextemp++;
	}


	contlengths.clear();
	for (int i = 0; i < contours.size(); i++) {
		double contlengthtmpt = 0;
		for (int j = 0; j < contours[i].size() - 1; j++) {
			float dx = contours[i][j + 1].x - contours[i][j].x, dy = contours[i][j + 1].y - contours[i][j].y;
			contlengthtmpt += std::sqrt(dx*dx + dy * dy);
		}
		float dx = contours[i].back().x - contours[i][0].x, dy = contours[i].back().y - contours[i][0].y;
		contlengthtmpt += std::sqrt(dx*dx + dy * dy);
		contlengths.push_back(contlengthtmpt);
	}



	return;
}






//【版本3】支持设置最大轮廓个数，个数达到某个阈值直接退出（vector存储子轮廓索引和兄弟轮廓索引）

void Getcontours_runs::GetContoursByRuns(Mat& ImageThresh, vector<vector<cv::Point>>& contours, vector<double>& contlengths, vector<int>& ConnectLabel, vector<int>& FatherIndex, vector<vector<int>>& SonIndex, int offset_x, int offset_y, int numthresh) {



	/////////////【0.】
	int ImageThreshRows_1 = ImageThresh.rows - 1;
	int ImageThreshCols_1 = ImageThresh.cols - 1;

	/////////////【1.预处理】
	//[1]创建活动子轮廓数组           //定义一个用来遍历轮廓集合用的头指针
	std::vector<ContourNew> ActiveContours;
	vector<cv::Point> LeftPoints, RightPoints;
	//
	std::vector<int> activecontournow;
	std::vector<int> ActiveContourIndexes;
	//临时变量
	int runstarttemp = 0;
	cv::Point start_thisrun, end_thisrun;
	int l_type, r_type;
	vector<int>::iterator vt_iter;
	int valuetemp, valuetemp1, valuetemp2;  //临时值
	int firstfather___start, lastfather_end;
	int start_now_sub1, end_now_add1;

	/////////////【2.遍历全图获取图象上的全部游程】
	std::vector<std::vector<RunLength>> runs(ImageThresh.rows);       //行数---该行的所有游程
	//    
	uchar graynow;
	int flag;
	for (int r = 0; r <= ImageThreshRows_1; r++) {
		flag = 0;
		//std::vector<RunLength> runs_thisrow;          //本行游程
		//
		uchar* ImageThresh_data_row = ImageThresh.ptr<uchar>(r);


		//【2.1】计算当前行的游程
		for (int c = 0; c <= ImageThreshCols_1; c++) {
			graynow = ImageThresh_data_row[c];
			//
			//【情况0】
			if (flag == 0 && graynow == 0) {
				continue;
			}
			//【情况1】新的run的开始
			if (flag == 0 && graynow != 0) {
				runstarttemp = c;
				flag = 1;
			}
			//【情况2】如果flag为1并且图像最后一列为1要结束当前run，并保存这个run
			if (c == ImageThreshCols_1) {   //flag == 1 && 
				//保存游程
				runs[r].push_back(RunLength(runstarttemp, c, r));
				flag = 0;
				continue;
			}
			//【情况3】如果当前为0，结束一个run并保存
			if (flag == 1 && graynow == 0) {
				//保存游程
				runs[r].push_back(RunLength(runstarttemp, c - 1, r));
				flag = 0;
				continue;
			}

		}
	}

	/////////////【3.分析上下两行之间的游程相互关系并生成轮廓】
	std::vector<RunLength> runs_lastrow = {};
	std::vector<RunLength> runs_thisrow = {};
	std::vector<RunLength> runs_nextrow = runs[0];
	int flagbreak = 0;
	//
	std::vector<int> index_intersectionwithlast;
	std::vector<int> index_intersectionwithnext;
	//
	std::vector<int> index_intersectionwithnext___now;
	std::vector<int> index_intersectionwithnext___last;

	//
	//【3.1】
	int start_now, end_now;
	int index_contour_left, index_contour_right;
	std::vector<ContourNew>::iterator ActiveContours_temp, left, right;
	int DoneCount = 0;
	std::vector<int>::reverse_iterator r_iter;

	//

//
	for (int r = 0; r < ImageThresh.rows; r++) {
		//【常用的临时变量抽取】
		int rownum_last = r - 1;
		int rownum_now = r;
		int rownum_next = r + 1;
		index_intersectionwithnext___last = index_intersectionwithnext___now;
		index_intersectionwithnext___now.resize(runs_nextrow.size() * 2);
		//【1】提取
		//上一行
		runs_lastrow = runs_thisrow;
		auto runs_lastrow_begin = runs_lastrow.begin();
		//本行
		runs_thisrow = runs_nextrow;
		//下一行
		runs_nextrow.clear();
		if (r + 1 >= 0 && r + 1 < runs.size()) {
			runs_nextrow = runs[r + 1];
		}
		auto runs_nextrow_begin = runs_nextrow.begin();


		//【2】遍历本行所有游程
		for (int i = 0; i < runs_thisrow.size(); i++) {
			//【2-0】【常用的临时变量抽取】
			start_now = runs_thisrow[i].start;
			end_now = runs_thisrow[i].end;
			start_thisrun.x = start_now;
			start_thisrun.y = rownum_now;
			end_thisrun.x = end_now;
			end_thisrun.y = rownum_now;
			//
			start_now_sub1 = start_now - 1;
			end_now_add1 = end_now + 1;


			//【2-1】找出上一行游程中与当前游程有交集的部分
			index_intersectionwithlast.clear();
			//[实现1]
			int j = -1;
			for (RunLength& element : runs_lastrow) {
				j++;
				if (element.end < start_now_sub1) {
					continue;
				}
				else if (end_now_add1 < element.start) {
					break;
				}
				else {
					index_intersectionwithlast.push_back(j);
				}
			}





			//[2]找出下一行与本行有交集的所有游程索引
			index_intersectionwithnext.clear();
			//[实现1]
			flagbreak = 0;
			j = -1;
			for (RunLength& element : runs_nextrow) {
				j++;
				if (element.end < start_now_sub1) {
					continue;
				}
				else if (end_now_add1 < element.start) {
					break;
				}
				else {
					index_intersectionwithnext.push_back(j);
					flagbreak = 1;
				}
			}
			if (flagbreak == 1) {
				index_intersectionwithnext___now[i * 2] = (index_intersectionwithnext.front());
				index_intersectionwithnext___now[i * 2 + 1] = (index_intersectionwithnext.back());   //index_intersectionwithnext.back()
			}
			else {
				index_intersectionwithnext___now[i * 2] = -1;
				index_intersectionwithnext___now[i * 2 + 1] = -1;
			}








			//[3]开始处理当前游程的轮廓关系
			//[3-1]分叉联通
			if (index_intersectionwithnext.size() > 1) {
				//【!!!】分叉联通：父游程在子游程行中找到多个与其联通的游程
				//【-------------------------------------------------创建内轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				for (int j = 0; j < index_intersectionwithnext.size() - 1; j++) {
					ContourNew contournew;
					contournew.ContourLeft.Size = 0;
					contournew.ContourLeft.insertBack__(runs_nextrow[index_intersectionwithnext[j]].runEnd);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j]].end + 1, rownum_now);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].start - 1, rownum_now);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].runStart);
					//
					//contournew.IndexBrother.Size = 0;
					//contournew.IndexSon.Size = 0;
					//
					contournew.IfActive = 1;
					contournew.type = 0;               //定义为内轮廓
					//
					ActiveContourIndexes.push_back(ActiveContours.size());
					activecontournow.push_back(ActiveContours.size());
					//
					LeftPoints.push_back(contournew.ContourLeft.tail->data);    //尾
					RightPoints.push_back(contournew.ContourLeft.head->data);  //头
					//
					ActiveContours.push_back(contournew);
				}
			}



			//[3-2]无父子轮廓(当前游程与上一行无交集)
			if (index_intersectionwithlast.size() == 0) {
				//【!!!】无父子轮廓：当前行未在上一行中中找到与其连通的游程
					//【-------------------------------------------------创建外轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				 //[1]创建一对外轮廓
				ContourNew contournew;
				contournew.ContourLeft.Size = 0;
				contournew.ContourLeft.insertBack__(end_thisrun);
				contournew.ContourLeft.insertBack(start_thisrun);
				contournew.IfActive = 1;
				contournew.type = 1;
				//
				//contournew.IndexBrother.Size = 0;
				//contournew.IndexSon.Size = 0;
				//
				ActiveContourIndexes.push_back(ActiveContours.size());
				activecontournow.push_back(ActiveContours.size());
				//
				LeftPoints.push_back(start_thisrun);    //尾
				RightPoints.push_back(end_thisrun);     //头
				//
				ActiveContours.push_back(contournew);
			}








			//[3-3]初始连通（当前游程第一个交集的上一行游程，也与本游程第一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast[0];
				if (index_intersectionwithnext___last[valuetemp2 * 2] == i) {
					valuetemp = find_contour(LeftPoints, runs_lastrow[valuetemp2].runStart);
					int valuetemp_1 = ActiveContourIndexes[valuetemp];
					firstfather___start = runs_lastrow[valuetemp2].start;
					//
					if (firstfather___start - start_now >= 2) {
						ActiveContours[valuetemp_1].ContourLeft.insertBack(firstfather___start - 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
					}
					else if (firstfather___start - start_now <= -2) {
						ActiveContours[valuetemp_1].ContourLeft.insertBack(firstfather___start + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
					}
					//
					activecontournow.push_back(valuetemp_1);
					//
					LeftPoints[valuetemp] = start_thisrun;
				}
			}



			//[3-4]交汇连通（当前游程与上一行有多个交集）
			if (index_intersectionwithlast.size() > 1) {
				//【!!!】交汇连通：当前行在上一行行中找到多个与其连通的游程
				//当前数组下可能存在多组交汇连通
				for (int a = 0; a < index_intersectionwithlast.size() - 1; a++) {
					/*【子轮廓联结】*/
					//[1]计算父游程1和父游程2

					//[2]找到当前交汇连通对应的左轮廓和右轮廓
					index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, runs_lastrow[index_intersectionwithlast[a + 1]].runStart)];
					ActiveContours[index_contour_left].ContourLeft.insertBack(runs_lastrow[index_intersectionwithlast[a + 1]].start - 1, rownum_now);

					index_contour_right = ActiveContourIndexes[find_contour(RightPoints, runs_lastrow[index_intersectionwithlast[a]].runEnd)];
					ActiveContours[index_contour_right].ContourLeft.insertFront(runs_lastrow[index_intersectionwithlast[a]].end + 1, rownum_now);


					//[3]分析指向关系
					if (index_contour_left == index_contour_right) {
						//互相指向
						//【------------------------------------------------内轮廓完结------------------------------------------------】
						left = ActiveContours.begin() + index_contour_left;
						left->IfActive = 0;
						left->type = 0;
						//
						DoneCount++;
						//
						valuetemp = find_int(ActiveContourIndexes, index_contour_left);
						if (valuetemp != -1) {
							LeftPoints.erase(LeftPoints.begin() + valuetemp);
							RightPoints.erase(RightPoints.begin() + valuetemp);
							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
						}
						//当前的最后一个活动子轮廓
						flag = 0;
						if (activecontournow.size() > 0) {
							ActiveContours_temp = ActiveContours.begin();
							for (r_iter = activecontournow.rbegin(); r_iter != activecontournow.rend(); r_iter++) {
								if ((ActiveContours_temp + *r_iter)->IfActive == 1) {
									activecontournow.erase(r_iter.base(), activecontournow.end());
									flag = 1;
									break;

								}
							}
							if (flag == 1) {
								ActiveContours_temp = ActiveContours_temp + activecontournow.back();
								if (ActiveContours_temp->type == 1) {
									ActiveContours_temp->IndexSon.push_back(index_contour_left);
									ActiveContours_temp->IndexSon.insert(ActiveContours_temp->IndexSon.end(), left->IndexBrother.begin(), left->IndexBrother.end());
									//
								}
								else {
									ActiveContours_temp->IndexBrother.push_back(index_contour_left);
									ActiveContours_temp->IndexBrother.insert(ActiveContours_temp->IndexBrother.end(), left->IndexBrother.begin(), left->IndexBrother.end());
									//
								}
							}
						}


						//【2023.09.20新增判断已完结轮廓个数】
						if (DoneCount >= numthresh) {
							break;
						}


					}
					else {
						//【-------------------------------------------------轮廓连接合并------------------------------------------------】
						//不互相指向
						//[0]
						left = ActiveContours.begin() + index_contour_left;
						right = ActiveContours.begin() + index_contour_right;
						//[1]处理轮廓点集
						left->ContourLeft.insertBack(right->ContourLeft);
						right->ContourLeft.head = nullptr;
						//[2]处理轮廓包含关系
						l_type = left->type;
						r_type = right->type;
						if (l_type == r_type) {
							//[1]两不同的外子轮廓联结，左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟

							left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());

						}
						else if (r_type == 1) {
							//[2]左轮廓的儿子成为右轮廓的兄弟，左轮廓的兄弟成为右轮廓的儿子

							left->IndexSon.insert(left->IndexSon.end(), right->IndexBrother.begin(), right->IndexBrother.end());
							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexSon.begin(), right->IndexSon.end());
							//

						}
						else {
							//[3]左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟，右轮廓的type值变为00
							left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
							//
							//
							left->type = 0;
						}
						//[3]
						right->IfActive = -1;
						//
						find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
						//
						LeftPoints[valuetemp] = (left->ContourLeft.tail->data);
						//
						if (valuetemp1 != -1) {
							LeftPoints.erase(LeftPoints.begin() + valuetemp1);
							RightPoints.erase(RightPoints.begin() + valuetemp1);
							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);

						}


					}

				}


				//【2023.09.20新增判断已完结轮廓个数】
				if (DoneCount >= numthresh) {
					break;
				}
			}


			//[3-5]终止连通（当前游程最后一个交集的上一行游程，也与本游程最后一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast.back();
				if (index_intersectionwithnext___last[valuetemp2 * 2 + 1] == i) {
					valuetemp = find_contour(RightPoints, runs_lastrow[valuetemp2].runEnd);
					int valuetemp_1 = ActiveContourIndexes[valuetemp];
					//
					lastfather_end = runs_lastrow[valuetemp2].end;   //当前游程的最后一个父游程
					if (lastfather_end - end_now >= 2) {
						ActiveContours[valuetemp_1].ContourLeft.insertFront(lastfather_end - 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
					}
					else if (lastfather_end - end_now <= -2) {
						ActiveContours[valuetemp_1].ContourLeft.insertFront(lastfather_end + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);

					}
					//
					activecontournow.push_back(valuetemp_1);
					//
					RightPoints[valuetemp] = end_thisrun;
				}

			}




			//[3-6]无子父轮廓（当前游程与下一行游程无交集）
			if (index_intersectionwithnext.size() == 0) {
				/*【子轮廓联结】*/

				//[2]找到p_left和p_right对应的轮廓索引
				index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, start_thisrun)];
				index_contour_right = ActiveContourIndexes[find_contour(RightPoints, end_thisrun)];


				//[3]分析指向关系
				if (index_contour_left == index_contour_right) {
					//互相指向
					//【-------------------------------------------------外轮廓完结------------------------------------------------】
					left = ActiveContours.begin() + index_contour_left;
					left->IfActive = 0;
					left->type = 1;
					//
					DoneCount++;
					//
					valuetemp = find_int(ActiveContourIndexes, index_contour_left);
					if (valuetemp != -1) {
						LeftPoints.erase(LeftPoints.begin() + valuetemp);
						RightPoints.erase(RightPoints.begin() + valuetemp);
						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
					}
					//当前的最后一个活动子轮廓
					flag = 0;
					if (activecontournow.size() > 0) {
						ActiveContours_temp = ActiveContours.begin();
						for (r_iter = activecontournow.rbegin(); r_iter != activecontournow.rend(); r_iter++) {
							if ((ActiveContours_temp + *r_iter)->IfActive == 1) {
								activecontournow.erase(r_iter.base(), activecontournow.end());
								flag = 1;
								break;

							}
						}
						if (flag == 1) {
							ActiveContours_temp = ActiveContours_temp + activecontournow.back();
							if (ActiveContours_temp->type == 1) {
								ActiveContours_temp->IndexBrother.push_back(index_contour_left);
								ActiveContours_temp->IndexBrother.insert(ActiveContours_temp->IndexBrother.end(), left->IndexBrother.begin(), left->IndexBrother.end());
								//

							}
							else {
								ActiveContours_temp->IndexSon.push_back(index_contour_left);
								ActiveContours_temp->IndexSon.insert(ActiveContours_temp->IndexSon.end(), left->IndexBrother.begin(), left->IndexBrother.end());
								//
							}
						}
					}


					//【2023.09.20新增判断已完结轮廓个数】
					if (DoneCount >= numthresh) {
						break;
					}


				}
				else {
					//【-------------------------------------------------轮廓连接合并------------------------------------------------】
					//不互相指向(将左轮廓并入右轮廓)
					left = ActiveContours.begin() + index_contour_left;
					right = ActiveContours.begin() + index_contour_right;
					//[1]处理轮廓
					left->ContourLeft.insertBack(right->ContourLeft);
					right->ContourLeft.head = nullptr;
					//[2]处理包含关系
					l_type = left->type;
					r_type = right->type;
					if (l_type == r_type) {
						//[1]两不同的内子轮廓联结，左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟

						left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
						left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
						//

					}
					else if (r_type == 0) {
						//[2]左轮廓的儿子成为右轮廓的兄弟，左轮廓的兄弟成为右轮廓的儿子
						left->IndexBrother.insert(left->IndexBrother.end(), right->IndexSon.begin(), right->IndexSon.end());
						left->IndexSon.insert(left->IndexSon.end(), right->IndexBrother.begin(), right->IndexBrother.end());
						//
					}

					else {   //if (r_type == 0 && l_type == 1)
						////[3]左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟，右轮廓的type值变为1

						left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
						left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
						//
						left->type = 1;
					}
					//[3]
					right->IfActive = -1;
					//right->clear();
					//更新轮廓端点列表index_contour_right
					find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
					LeftPoints[valuetemp] = (left->ContourLeft.tail->data);
					//index_contour_left从活动轮廓索引中去除
					if (valuetemp1 != -1) {
						LeftPoints.erase(LeftPoints.begin() + valuetemp1);
						RightPoints.erase(RightPoints.begin() + valuetemp1);
						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);
					}

				}



				//【2023.09.20新增判断已完结轮廓个数】
				if (DoneCount >= numthresh) {
					break;
				}

			}
			//timeins4 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
			//start = static_cast<double>(getTickCount());
		}


		if (DoneCount >= numthresh) {
			break;
		}
	}






	cv::Point offset = cv::Point(offset_x, offset_y);
	/////////////【4.整理最终的轮廓结果】
	contours = vector<vector<cv::Point>>(DoneCount);
	ConnectLabel = vector<int>(DoneCount);
	SonIndex = vector<vector<int>>(DoneCount);
	FatherIndex = vector<int>(DoneCount, -1);

	//[1创建索引对照表（原始轮廓列表中的indexori对应结果轮廓中的索引）
	vector<int> LabelMap_ori_to_now(ActiveContours.size(), -1);
	valuetemp = 0;
	valuetemp1 = ActiveContours.size();
	for (int i = 0; i < valuetemp1; i++) {
		if (ActiveContours[i].IfActive ==0) {
			LabelMap_ori_to_now[i] = valuetemp;
			valuetemp++;
		}
	}


	//[2]
	vector<cv::Point> currectcontour;
	vector<int> currectindex;
	Nodecontour* current = nullptr;
	Nodecontour* current_next = nullptr;
	NodeInt* currentint = nullptr;
	NodeInt* currentint_next = nullptr;
	int b;
	int j;
	valuetemp = -1;
	int indextemp = 0;
	for (ContourNew&element : ActiveContours) {
		valuetemp++;
		//[2-1]
		if (element.IfActive !=0 ) {
			element.ContourLeft.releaseContoursLinkedList();
			continue;
		}
		//[2-2]
		//实现1
		b = element.ContourLeft.Size;
		contours[indextemp].resize(b);
		j = 0;
		while (element.ContourLeft.head) {
			contours[indextemp][j] = element.ContourLeft.head->data + offset;
			//
			Nodecontour* temp = element.ContourLeft.head;
			element.ContourLeft.head = temp->next;
			element.ContourLeft.Size--;
			if (temp->prev) {
				temp->prev = nullptr;
			}
			delete temp;
			temp = nullptr;
			j++;
		}

		//
		if (contours[indextemp].size() > 1 && contours[indextemp].back() == contours[indextemp].front()) {
			contours[indextemp].pop_back();
		}
		ConnectLabel[indextemp] = element.type;
		//
		for (int&element1 : element.IndexSon) {
			if (ActiveContours[element1].IfActive!=0) {
				continue;
			}
			FatherIndex[LabelMap_ori_to_now[element1]] = indextemp;
			SonIndex[indextemp].push_back(LabelMap_ori_to_now[element1]);
		}

		//
		//element.IndexBrother.releaseIndexessLinkedList();
		indextemp++;
	}


	contlengths.clear();
	for (int i = 0; i < contours.size(); i++) {
		double contlengthtmpt = 0;
		for (int j = 0; j < contours[i].size() - 1; j++) {
			float dx = contours[i][j + 1].x - contours[i][j].x, dy = contours[i][j + 1].y - contours[i][j].y;
			contlengthtmpt += std::sqrt(dx*dx + dy * dy);
		}
		float dx = contours[i].back().x - contours[i][0].x, dy = contours[i].back().y - contours[i][0].y;
		contlengthtmpt += std::sqrt(dx*dx + dy * dy);
		contlengths.push_back(contlengthtmpt);
	}



	return;
}






//【版本4】

//void Getcontours_runs::GetContoursByRuns(Mat& ImageThresh, vector<vector<cv::Point>>& contours, vector<double>& contlengths, vector<int>& ConnectLabel, vector<int>& FatherIndex, vector<vector<int>>& SonIndex, int offset_x, int offset_y, int numthresh) {
//
//
//	/////////////【0.清空结果】
//	//contours.clear();
//	//ConnectLabel.clear();
//	//FatherIndex.clear();
//	int ImageThreshRows_1 = ImageThresh.rows - 1;
//	int ImageThreshCols_1 = ImageThresh.cols - 1;
//
//	/////////////【1.预处理】
//	//[1]创建活动子轮廓数组           //定义一个用来遍历轮廓集合用的头指针
//	std::vector<ContourNew> ActiveContours;
//	vector<cv::Point> LeftPoints, RightPoints;
//	//
//	std::vector<int> activecontournow;
//	std::vector<int> ActiveContourIndexes;
//	//临时变量
//	int runstarttemp = 0;
//	cv::Point start_thisrun, end_thisrun;
//	int l_type, r_type;
//	vector<int>::iterator vt_iter;
//	int valuetemp, valuetemp1, valuetemp2;  //临时值
//	int firstfather___start, lastfather_end;
//	int start_now_sub1, end_now_add1;
//
//	/////////////【2.遍历全图获取图象上的全部游程】
//	/////////////【2.遍历全图获取图象上的全部游程】
//	std::vector<std::vector<RunLength>> runs(ImageThresh.rows);       //行数---该行的所有游程
//	//    
//	uchar graynow;
//	int flag;
//	for (int r = 0; r <= ImageThreshRows_1; r++) {
//		flag = 0;
//		//std::vector<RunLength> runs_thisrow;          //本行游程
//		//
//		uchar* ImageThresh_data_row = ImageThresh.ptr<uchar>(r);
//
//
//		//【2.1】计算当前行的游程
//		for (int c = 0; c <= ImageThreshCols_1; c++) {
//			graynow = ImageThresh_data_row[c];
//			//
//			//【情况0】
//			if (flag == 0 && graynow == 0) {
//				continue;
//			}
//			//【情况1】新的run的开始
//			if (flag == 0 && graynow != 0) {
//				runstarttemp = c;
//				flag = 1;
//			}
//			//【情况2】如果flag为1并且图像最后一列为1要结束当前run，并保存这个run
//			if (c == ImageThreshCols_1) {   //flag == 1 && 
//				//保存游程
//				runs[r].push_back(RunLength(runstarttemp, c, r));
//				flag = 0;
//				continue;
//			}
//			//【情况3】如果当前为0，结束一个run并保存
//			if (flag == 1 && graynow == 0) {
//				//保存游程
//				runs[r].push_back(RunLength(runstarttemp, c - 1, r));
//				flag = 0;
//				continue;
//			}
//
//		}
//	}
//
//	/////////////【3.分析上下两行之间的游程相互关系并生成轮廓】
//	std::vector<RunLength> runs_lastrow = {};
//	std::vector<RunLength> runs_thisrow = {};
//	std::vector<RunLength> runs_nextrow = runs[0];
//	int flagbreak = 0;
//	//
//	std::vector<int> index_intersectionwithlast;
//	std::vector<int> index_intersectionwithnext;
//	//
//	std::vector<int> index_intersectionwithnext___now;
//	std::vector<int> index_intersectionwithnext___last;
//
//	//
//	//【3.1】
//	int start_now, end_now;
//	int index_contour_left, index_contour_right;
//	std::vector<ContourNew>::iterator ActiveContours_temp, left, right;
//	int DoneCount = 0;
//	std::vector<int>::reverse_iterator r_iter;
//
//	//
//
////
//	for (int r = 0; r < ImageThresh.rows; r++) {
//		//【常用的临时变量抽取】
//		int rownum_last = r - 1;
//		int rownum_now = r;
//		int rownum_next = r + 1;
//		index_intersectionwithnext___last = index_intersectionwithnext___now;
//		index_intersectionwithnext___now.resize(runs_nextrow.size() * 2);
//		//【1】提取
//		//上一行
//		runs_lastrow = runs_thisrow;
//		auto runs_lastrow_begin = runs_lastrow.begin();
//		//本行
//		runs_thisrow = runs_nextrow;
//		//下一行
//		runs_nextrow.clear();
//		if (r + 1 >= 0 && r + 1 < runs.size()) {
//			runs_nextrow = runs[r + 1];
//		}
//		auto runs_nextrow_begin = runs_nextrow.begin();
//
//
//		//----------------------------------------------------------------------------------------------------------------------------------------------------//
//		//【2】遍历本行所有游程
//		for (int i = 0; i < runs_thisrow.size(); i++) {
//			//【2-0】【常用的临时变量抽取】
//			start_now = runs_thisrow[i].start;
//			end_now = runs_thisrow[i].end;
//			start_thisrun.x = start_now;
//			start_thisrun.y = rownum_now;
//			end_thisrun.x = end_now;
//			end_thisrun.y = rownum_now;
//			//
//			start_now_sub1 = start_now - 1;
//			end_now_add1 = end_now + 1;
//
//
//			//【2-1】找出上一行游程中与当前游程有交集的部分
//			index_intersectionwithlast.clear();
//			//[实现1]
//			int j = -1;
//			for (RunLength& element : runs_lastrow) {
//				j++;
//				if (element.end < start_now_sub1) {
//					continue;
//				}
//				else if (end_now_add1 < element.start) {
//					break;
//				}
//				else {
//					index_intersectionwithlast.push_back(j);
//				}
//			}
//
//
//
//
//
//			//[2]找出下一行与本行有交集的所有游程索引
//			index_intersectionwithnext.clear();
//			//[实现1]
//			flagbreak = 0;
//			j = -1;
//			for (RunLength& element : runs_nextrow) {
//				j++;
//				if (element.end < start_now_sub1) {
//					continue;
//				}
//				else if (end_now_add1 < element.start) {
//					break;
//				}
//				else {
//					index_intersectionwithnext.push_back(j);
//					flagbreak = 1;
//				}
//			}
//			if (flagbreak == 1) {
//				index_intersectionwithnext___now[i * 2] = (index_intersectionwithnext.front());
//				index_intersectionwithnext___now[i * 2 + 1] = (index_intersectionwithnext.back());   //index_intersectionwithnext.back()
//			}
//			else {
//				index_intersectionwithnext___now[i * 2] = -1;
//				index_intersectionwithnext___now[i * 2 + 1] = -1;
//			}
//
//
//
//
//
//
//
//
//			//[3]开始处理当前游程的轮廓关系
//			//[3-1]分叉联通
//			if (index_intersectionwithnext.size() > 1) {
//				//【!!!】分叉联通：父游程在子游程行中找到多个与其联通的游程
//				//【-------------------------------------------------创建内轮廓------------------------------------------------】
//				/*【子轮廓创建】*/
//				for (int j = 0; j < index_intersectionwithnext.size() - 1; j++) {
//					ContourNew contournew;
//					contournew.ContourLeft.Size = 0;
//					contournew.ContourLeft.insertBack__(runs_nextrow[index_intersectionwithnext[j]].runEnd);
//					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j]].end + 1, rownum_now);
//					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].start - 1, rownum_now);
//					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].runStart);
//					//
//					contournew.IndexBrother.Size = 0;
//					contournew.IndexSon.Size = 0;
//					//
//					contournew.IfActive = 1;
//					contournew.type = 0;               //定义为内轮廓
//					//
//					ActiveContourIndexes.push_back(ActiveContours.size());
//					activecontournow.push_back(ActiveContours.size());
//					//
//					LeftPoints.push_back(contournew.ContourLeft.tail->data);    //尾
//					RightPoints.push_back(contournew.ContourLeft.head->data);  //头
//					//
//					ActiveContours.push_back(contournew);
//				}
//			}
//
//
//
//			//[3-2]无父子轮廓(当前游程与上一行无交集)
//			if (index_intersectionwithlast.size() == 0) {
//				//【!!!】无父子轮廓：当前行未在上一行中中找到与其连通的游程
//					//【-------------------------------------------------创建外轮廓------------------------------------------------】
//				/*【子轮廓创建】*/
//				 //[1]创建一对外轮廓
//				ContourNew contournew;
//				contournew.ContourLeft.Size = 0;
//				contournew.ContourLeft.insertBack__(end_thisrun);
//				contournew.ContourLeft.insertBack(start_thisrun);
//				contournew.IfActive = 1;
//				contournew.type = 1;
//				//
//				contournew.IndexBrother.Size = 0;
//				contournew.IndexSon.Size = 0;
//				//
//				ActiveContourIndexes.push_back(ActiveContours.size());
//				activecontournow.push_back(ActiveContours.size());
//				//
//				LeftPoints.push_back(start_thisrun);    //尾
//				RightPoints.push_back(end_thisrun);     //头
//				//
//				ActiveContours.push_back(contournew);
//			}
//
//
//
//			//double start;
//			//start = static_cast<double>(getTickCount());
//
//
//
//
//
//			//[3-3]初始连通（当前游程第一个交集的上一行游程，也与本游程第一个交集）
//			if (index_intersectionwithlast.size() >= 1) {
//				valuetemp2 = index_intersectionwithlast[0];
//				if (index_intersectionwithnext___last[valuetemp2 * 2] == i) {
//					valuetemp = find_contour(LeftPoints, runs_lastrow[valuetemp2].runStart);
//					int valuetemp_1 = ActiveContourIndexes[valuetemp];
//					firstfather___start = runs_lastrow[valuetemp2].start;
//					//
//					if (firstfather___start - start_now >= 2) {
//						ActiveContours[valuetemp_1].ContourLeft.insertBack(firstfather___start - 1, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
//					}
//					else if (firstfather___start - start_now <= -2) {
//						ActiveContours[valuetemp_1].ContourLeft.insertBack(firstfather___start + 1, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
//					}
//					else {
//						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
//					}
//					//
//					activecontournow.push_back(valuetemp_1);
//					//
//					LeftPoints[valuetemp] = start_thisrun;
//				}
//			}
//
//
//			//timeins1 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
//			//start = static_cast<double>(getTickCount());
//
//
//
//			//[3-4]交汇连通（当前游程与上一行有多个交集）
//			if (index_intersectionwithlast.size() > 1) {
//				//【!!!】交汇连通：当前行在上一行行中找到多个与其连通的游程
//				//当前数组下可能存在多组交汇连通
//				for (int a = 0; a < index_intersectionwithlast.size() - 1; a++) {
//					/*【子轮廓联结】*/
//					//[1]计算父游程1和父游程2
//
//					//[2]找到当前交汇连通对应的左轮廓和右轮廓
//					index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, runs_lastrow[index_intersectionwithlast[a + 1]].runStart)];
//					ActiveContours[index_contour_left].ContourLeft.insertBack(runs_lastrow[index_intersectionwithlast[a + 1]].start - 1, rownum_now);
//
//					index_contour_right = ActiveContourIndexes[find_contour(RightPoints, runs_lastrow[index_intersectionwithlast[a]].runEnd)];
//					ActiveContours[index_contour_right].ContourLeft.insertFront(runs_lastrow[index_intersectionwithlast[a]].end + 1, rownum_now);
//
//
//					//[3]分析指向关系
//					if (index_contour_left == index_contour_right) {
//						//互相指向
//						//【------------------------------------------------内轮廓完结------------------------------------------------】
//						left = ActiveContours.begin() + index_contour_left;
//						left->IfActive = 0;
//						left->type = 0;
//						//
//						DoneCount++;
//						//
//						valuetemp = find_int(ActiveContourIndexes, index_contour_left);
//						if (valuetemp != -1) {
//							LeftPoints.erase(LeftPoints.begin() + valuetemp);
//							RightPoints.erase(RightPoints.begin() + valuetemp);
//							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
//						}
//						//当前的最后一个活动子轮廓
//						flag = 0;
//						if (activecontournow.size() > 0) {
//							ActiveContours_temp = ActiveContours.begin();
//							for (r_iter = activecontournow.rbegin(); r_iter != activecontournow.rend(); r_iter++) {
//								if ((ActiveContours_temp + *r_iter)->IfActive==1) {
//									activecontournow.erase(r_iter.base(), activecontournow.end());
//									flag = 1;
//									break;
//
//								}
//							}
//							if (flag == 1) {
//								ActiveContours_temp = ActiveContours_temp + activecontournow.back();
//								if (ActiveContours_temp->type == 1) {
//									ActiveContours_temp->IndexSon.insertBack(index_contour_left);
//									ActiveContours_temp->IndexSon.insertBack(left->IndexBrother);
//									//
//									left->IndexBrother.head = nullptr;
//								}
//								else {
//									ActiveContours_temp->IndexBrother.insertBack(index_contour_left);
//									ActiveContours_temp->IndexBrother.insertBack(left->IndexBrother);
//									//
//									left->IndexBrother.head = nullptr;
//								}
//							}
//						}
//
//
//						//【2023.09.20新增判断已完结轮廓个数】
//						if (DoneCount >= numthresh) {
//							break;
//						}
//					}
//					else {
//						//【-------------------------------------------------轮廓连接合并------------------------------------------------】
//						//不互相指向
//						//[0]
//						left = ActiveContours.begin() + index_contour_left;
//						right = ActiveContours.begin() + index_contour_right;
//						//[1]处理轮廓点集
//						left->ContourLeft.insertBack(right->ContourLeft);
//						right->ContourLeft.head = nullptr;
//						//[2]处理轮廓包含关系
//						l_type = left->type;
//						r_type = right->type;
//						if (l_type == r_type) {
//							//[1]两不同的外子轮廓联结，左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟
//
//							left->IndexSon.insertBack(right->IndexSon);
//							left->IndexBrother.insertBack(right->IndexBrother);
//							right->IndexSon.head = nullptr;
//							right->IndexBrother.head = nullptr;
//
//						}
//						else if (r_type == 1) {
//							//[2]左轮廓的儿子成为右轮廓的兄弟，左轮廓的兄弟成为右轮廓的儿子
//
//							left->IndexSon.insertBack(right->IndexBrother);
//							left->IndexBrother.insertBack(right->IndexSon);
//							//
//							right->IndexSon.head = nullptr;
//							right->IndexBrother.head = nullptr;
//
//						}
//						else {
//							//[3]左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟，右轮廓的type值变为00
//							left->IndexSon.insertBack(right->IndexSon);
//							left->IndexBrother.insertBack(right->IndexBrother);
//							//
//							right->IndexSon.head = nullptr;
//							right->IndexBrother.head = nullptr;
//							//
//							left->type = 0;
//						}
//						//[3]
//						right->IfActive = -1;
//						//
//						find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
//						//
//						LeftPoints[valuetemp] = (left->ContourLeft.tail->data);
//						//
//						if (valuetemp1 != -1) {
//							LeftPoints.erase(LeftPoints.begin() + valuetemp1);
//							RightPoints.erase(RightPoints.begin() + valuetemp1);
//							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);
//
//						}
//
//
//					}
//
//
//				}
//
//
//				//【2023.09.20新增判断已完结轮廓个数】
//				if (DoneCount >= numthresh) {
//					break;
//				}
//			}
//
//
//			//timeins2 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
//			//start = static_cast<double>(getTickCount());
//
//
//
//			//[3-5]终止连通（当前游程最后一个交集的上一行游程，也与本游程最后一个交集）
//			if (index_intersectionwithlast.size() >= 1) {
//				valuetemp2 = index_intersectionwithlast.back();
//				if (index_intersectionwithnext___last[valuetemp2 * 2 + 1] == i) {
//					valuetemp = find_contour(RightPoints, runs_lastrow[valuetemp2].runEnd);
//					int valuetemp_1 = ActiveContourIndexes[valuetemp];
//					//
//					lastfather_end = runs_lastrow[valuetemp2].end;   //当前游程的最后一个父游程
//					if (lastfather_end - end_now >= 2) {
//						ActiveContours[valuetemp_1].ContourLeft.insertFront(lastfather_end - 1, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
//					}
//					else if (lastfather_end - end_now <= -2) {
//						ActiveContours[valuetemp_1].ContourLeft.insertFront(lastfather_end + 1, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
//					}
//					else {
//						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
//
//					}
//					//
//					activecontournow.push_back(valuetemp_1);
//					//
//					RightPoints[valuetemp] = end_thisrun;
//				}
//
//			}
//
//
//
//			//timeins3 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
//			//start = static_cast<double>(getTickCount());
//
//
//
//
//			//[3-6]无子父轮廓（当前游程与下一行游程无交集）
//			if (index_intersectionwithnext.size() == 0) {
//				/*【子轮廓联结】*/
//
//				//[2]找到p_left和p_right对应的轮廓索引
//				index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, start_thisrun)];
//				index_contour_right = ActiveContourIndexes[find_contour(RightPoints, end_thisrun)];
//
//
//				//[3]分析指向关系
//				if (index_contour_left == index_contour_right) {
//					//互相指向
//					//【-------------------------------------------------外轮廓完结------------------------------------------------】
//					left = ActiveContours.begin() + index_contour_left;
//					left->IfActive = 0;
//					left->type = 1;
//					//
//					DoneCount++;
//					//
//					valuetemp = find_int(ActiveContourIndexes, index_contour_left);
//					if (valuetemp != -1) {
//						LeftPoints.erase(LeftPoints.begin() + valuetemp);
//						RightPoints.erase(RightPoints.begin() + valuetemp);
//						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
//					}
//					//当前的最后一个活动子轮廓
//					flag = 0;
//					if (activecontournow.size() > 0) {
//						ActiveContours_temp = ActiveContours.begin();
//						for (r_iter = activecontournow.rbegin(); r_iter != activecontournow.rend(); r_iter++) {
//							if ((ActiveContours_temp + *r_iter)->IfActive==1) {
//								activecontournow.erase(r_iter.base(), activecontournow.end());
//								flag = 1;
//								break;
//
//							}
//						}
//						if (flag == 1) {
//							ActiveContours_temp = ActiveContours_temp + activecontournow.back();
//							if (ActiveContours_temp->type == 1) {
//								ActiveContours_temp->IndexBrother.insertBack(index_contour_left);
//								ActiveContours_temp->IndexBrother.insertBack(left->IndexBrother);
//								//
//								left->IndexBrother.head = nullptr;
//
//							}
//							else {
//								ActiveContours_temp->IndexSon.insertBack(index_contour_left);
//								ActiveContours_temp->IndexSon.insertBack(left->IndexBrother);
//								//
//								left->IndexBrother.head = nullptr;
//							}
//						}
//					}
//
//
//					//【2023.09.20新增判断已完结轮廓个数】
//					if (DoneCount >= numthresh) {
//						break;
//					}
//
//				}
//				else {
//					//【-------------------------------------------------轮廓连接合并------------------------------------------------】
//					//不互相指向(将左轮廓并入右轮廓)
//					left = ActiveContours.begin() + index_contour_left;
//					right = ActiveContours.begin() + index_contour_right;
//					//[1]处理轮廓
//					left->ContourLeft.insertBack(right->ContourLeft);
//					right->ContourLeft.head = nullptr;
//					//[2]处理包含关系
//					l_type = left->type;
//					r_type = right->type;
//					if (l_type == r_type) {
//						//[1]两不同的内子轮廓联结，左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟
//
//						left->IndexSon.insertBack(right->IndexSon);
//						left->IndexBrother.insertBack(right->IndexBrother);
//						//
//						right->IndexSon.head = nullptr;
//						right->IndexBrother.head = nullptr;
//
//					}
//					else if (r_type == 0) {
//						//[2]左轮廓的儿子成为右轮廓的兄弟，左轮廓的兄弟成为右轮廓的儿子
//						left->IndexBrother.insertBack(right->IndexSon);
//						left->IndexSon.insertBack(right->IndexBrother);
//						//
//						right->IndexSon.head = nullptr;
//						right->IndexBrother.head = nullptr;
//					}
//
//					else {   //if (r_type == 0 && l_type == 1)
//						////[3]左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟，右轮廓的type值变为1
//
//						left->IndexSon.insertBack(right->IndexSon);
//						left->IndexBrother.insertBack(right->IndexBrother);
//						//
//						right->IndexSon.head = nullptr;
//						right->IndexBrother.head = nullptr;
//						left->type = 1;
//					}
//					//[3]
//					right->IfActive = -1;
//					//right->clear();
//					//更新轮廓端点列表index_contour_right
//					find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
//					LeftPoints[valuetemp] = (left->ContourLeft.tail->data);
//					//index_contour_left从活动轮廓索引中去除
//					if (valuetemp1 != -1) {
//						LeftPoints.erase(LeftPoints.begin() + valuetemp1);
//						RightPoints.erase(RightPoints.begin() + valuetemp1);
//						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);
//					}
//
//				}
//
//
//			}
//
//
//
//
//			//timeins4 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
//			//start = static_cast<double>(getTickCount());
//		}
//
//
//
//
//
//		//【2023.09.20新增判断已完结轮廓个数】
//		if (DoneCount >= numthresh) {
//			break;
//		}
//	}
//
//	cv::Point offset = cv::Point(offset_x, offset_y);
//
//	/////////////【4.整理最终的轮廓结果】
//	contours = vector<vector<cv::Point>>(DoneCount);
//	ConnectLabel = vector<int>(DoneCount);
//	SonIndex = vector<vector<int>>(DoneCount);
//	FatherIndex = vector<int>(DoneCount, -1);
//
//	//[1创建索引对照表（原始轮廓列表中的indexori对应结果轮廓中的索引）
//	vector<int> LabelMap_ori_to_now(ActiveContours.size(), -1);
//	valuetemp = 0;
//	valuetemp1 = ActiveContours.size();
//	for (int i = 0; i < valuetemp1; i++) {
//		if (ActiveContours[i].IfActive ==0) {
//			LabelMap_ori_to_now[i] = valuetemp;
//			valuetemp++;
//		}
//	}
//
//	//[2]整理contours和ConnectLabel
//	//[3]临时变量
//	vector<cv::Point> currectcontour;
//	vector<int> currectindex;
//	Nodecontour* current = nullptr;
//	Nodecontour* current_next = nullptr;
//	NodeInt* currentint = nullptr;
//	NodeInt* currentint_next = nullptr;
//	int b;
//	int j;
//	valuetemp = -1;
//	int indextemp = 0;
//	for (ContourNew&element : ActiveContours) {
//		valuetemp++;
//		//[2-1]
//		if (element.IfActive !=0) {
//			element.IndexBrother.releaseIndexessLinkedList();
//			element.IndexSon.releaseIndexessLinkedList();
//			element.ContourLeft.releaseContoursLinkedList();
//			continue;
//		}
//		//[2-2]
//		//实现1
//		b = element.ContourLeft.Size;
//		contours[indextemp].resize(b);
//		//current = element.ContourLeft.head;
//		//for (j = 0; j < b; j++) {
//		//	if (current) {
//		//		contours[indextemp][j] = current->data + offset;    //current->data
//		//		//current = current->next;
//		//		current_next = current->next;
//		//		delete current;
//		//		current = current_next;
//		//	}
//		//}
//		//实现2
//		j = 0;
//		while (element.ContourLeft.head) {
//			contours[indextemp][j] = element.ContourLeft.head->data + offset;
//			//
//			Nodecontour* temp = element.ContourLeft.head;
//			element.ContourLeft.head = temp->next;
//			element.ContourLeft.Size--;
//			if (temp->prev) {
//				temp->prev = nullptr;
//			}
//			delete temp;
//			temp = nullptr;
//			j++;
//		}
//
//		//
//		if (contours[indextemp].size() > 1 && contours[indextemp].back() == contours[indextemp].front()) {
//			contours[indextemp].pop_back();
//		}
//		ConnectLabel[indextemp] = element.type;
//		//[4]其他中间结果赋值
//		b = element.IndexSon.Size;
//		SonIndex[indextemp].resize(b);
//		//实现1
//		//currentint = element.IndexSon.head;
//		//for (j = 0; j < b; j++) {
//		//	if (currentint) {
//		//		FatherIndex[LabelMap_ori_to_now[currentint->data]] = indextemp;
//		//		SonIndex[indextemp][j] = LabelMap_ori_to_now[currentint->data];
//		//		//currentint = currentint->next;
//		//		////
//		//		currentint_next = currentint->next;
//		//		delete currentint;
//		//		currentint = currentint_next;
//		//	}
//		//}
//		//实现2
//		j = 0;
//		while (element.IndexSon.head) {
//			if (ActiveContours[currentint->data].IfActive == 0) {
//				FatherIndex[LabelMap_ori_to_now[currentint->data]] = indextemp;
//				SonIndex[indextemp][j] = LabelMap_ori_to_now[currentint->data];
//			}
//			//
//			NodeInt* temp = element.IndexSon.head;
//			element.IndexSon.head = temp->next;
//			element.IndexSon.Size--;
//			delete temp;
//			temp = nullptr;
//			j++;
//		}
//
//
//		//
//		element.IndexBrother.releaseIndexessLinkedList();
//		//element.IndexSon.releaseIndexessLinkedList();
//		//element.ContourLeft.releaseContoursLinkedList();
//		indextemp++;
//	}
//
//
//	contlengths.clear();
//	for (int i = 0; i < contours.size(); i++) {
//		double contlengthtmpt = 0;
//		for (int j = 0; j < contours[i].size() - 1; j++) {
//			float dx = contours[i][j + 1].x - contours[i][j].x, dy = contours[i][j + 1].y - contours[i][j].y;
//			contlengthtmpt += std::sqrt(dx*dx + dy * dy);
//		}
//		contlengths.push_back(contlengthtmpt);
//	}
//
//
//
//	return;
//}

