#include "pch.h"
#include"Getcontours.h"
#include"BlobResultType.h"







////【版本2】vector存储子轮廓索引和兄弟轮廓索引，不泄露内存
//
//void Getcontours::GetContoursByRuns(Mat& ImageThresh, vector<vector<cv::Point>>& contours, vector<double>& areas, vector<int>& ConnectLabel, vector<int>& FatherIndex, vector<vector<int>>& SonIndex, int offset_x, int offset_y) {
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
//	std::vector<int> activecontournow;
//	//
//	vector<contourFeature> ContourFeatures;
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
//	std::vector<std::vector<Run>> runs(ImageThresh.rows);       //行数---该行的所有游程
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
//				runs[r].push_back(Run(runstarttemp, c, r));
//				flag = 0;
//				continue;
//			}
//			//【情况3】如果当前为0，结束一个run并保存
//			if (flag == 1 && graynow == 0) {
//				//保存游程
//				runs[r].push_back(Run(runstarttemp, c - 1, r));
//				flag = 0;
//				continue;
//			}
//
//		}
//	}
//
//	/////////////【3.分析上下两行之间的游程相互关系并生成轮廓】
//	std::vector<Run> runs_lastrow = {};
//	std::vector<Run> runs_thisrow = {};
//	std::vector<Run> runs_nextrow = runs[0];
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
//			for (Run& element : runs_lastrow) {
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
//			for (Run& element : runs_nextrow) {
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
//
//			//[3-2]无父子轮廓(当前游程与上一行无交集)
//			if (index_intersectionwithlast.size() == 0) {
//				//【!!!】无父子轮廓：当前行未在上一行中中找到与其连通的游程
//					//【-------------------------------------------------创建外轮廓------------------------------------------------】
//				/*【子轮廓创建】*/
//				 //[1]创建一对外轮廓
//				ContourNew contournew;
//				contournew.ContourLeftheadx = end_thisrun.x;
//				contournew.ContourLeftheady = end_thisrun.y;
//				contournew.ContourLefttailx = start_thisrun.x;
//				contournew.ContourLefttaily = start_thisrun.y;
//				//
//				contournew.ContourLeftSubPixel.Size = 0;
//				contournew.ContourLeftSubPixel.insertBack__(end_thisrun.x + 1, end_thisrun.y);
//				contournew.ContourLeftSubPixel.insertBack(start_thisrun.x, start_thisrun.y);
//
//				contournew.IfActive = 1;
//				contournew.type = 1;
//				//
//				//contournew.IndexBrother.Size = 0;
//				//contournew.IndexSon.Size = 0;
//				//
//				activecontournow.push_back(ActiveContours.size());
//				ContourFeatures.emplace_back(start_thisrun.x, start_thisrun.y, end_thisrun.x, end_thisrun.y, ActiveContours.size());
//				//
//				ActiveContours.push_back(contournew);
//			}
//
//
//
//			//[3-1]分叉联通
//			if (index_intersectionwithnext.size() > 1) {
//				//【!!!】分叉联通：父游程在子游程行中找到多个与其联通的游程
//				//【-------------------------------------------------创建内轮廓------------------------------------------------】
//				/*【子轮廓创建】*/
//				for (int j = 0; j < index_intersectionwithnext.size() - 1; j++) {
//					ContourNew contournew;
//					//
//					Run& rj = runs_nextrow[index_intersectionwithnext[j]];
//					Run& rj1 = runs_nextrow[index_intersectionwithnext[j + 1]];
//					//
//					contournew.ContourLeftheadx = rj.end;
//					contournew.ContourLeftheady = rj.rownum;
//					contournew.ContourLefttailx = rj1.start;
//					contournew.ContourLefttaily = rj1.rownum;
//					//
//					contournew.ContourLeftSubPixel.Size = 0;
//					contournew.ContourLeftSubPixel.insertBack__(rj.end + 1, rj.rownum + 1);
//					contournew.ContourLeftSubPixel.insertBack(rj.end + 1, rownum_now + 1);
//					contournew.ContourLeftSubPixel.insertBack(rj1.start, rownum_now + 1);
//					contournew.ContourLeftSubPixel.insertBack(rj1.start, rownum_now + 2);
//					//
//					//contournew.IndexBrother.Size = 0;
//					//contournew.IndexSon.Size = 0;
//					//
//					contournew.IfActive = 1;
//					contournew.type = 0;               //定义为内轮廓
//					//
//					activecontournow.push_back(ActiveContours.size());
//					ContourFeatures.emplace_back(contournew.ContourLefttailx, contournew.ContourLefttaily, contournew.ContourLeftheadx, contournew.ContourLeftheady, ActiveContours.size());
//					//
//					ActiveContours.push_back(contournew);
//				}
//			}
//
//
//
//
//
//
//
//
//			//[3-3]初始连通（当前游程第一个交集的上一行游程，也与本游程第一个交集）
//			if (index_intersectionwithlast.size() >= 1) {
//				valuetemp2 = index_intersectionwithlast[0];
//				if (index_intersectionwithnext___last[valuetemp2 * 2] == i) {
//					int valuetemp_1 = find_contour_left_index(ContourFeatures, runs_lastrow[valuetemp2].start, runs_lastrow[valuetemp2].rownum, start_thisrun.x, start_thisrun.y);
//					//
//					firstfather___start = runs_lastrow[valuetemp2].start;
//					//
//					ActiveContours[valuetemp_1].ContourLefttailx = start_thisrun.x;
//					ActiveContours[valuetemp_1].ContourLefttaily = start_thisrun.y;
//					//
//					if (firstfather___start - start_now >= 2) {
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(firstfather___start - 1, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrun.x, start_thisrun.y);
//					}
//					else if (firstfather___start - start_now <= -2) {
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(firstfather___start + 1, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrun.x, start_thisrun.y);
//					}
//					else {
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrun.x, start_thisrun.y);
//					}
//					//
//					activecontournow.push_back(valuetemp_1);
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
//					//[1]
//					Run& ra = runs_lastrow[index_intersectionwithlast[a]];
//					Run& ra1 = runs_lastrow[index_intersectionwithlast[a + 1]];
//
//
//					//[2]找到当前交汇连通对应的左轮廓和右轮廓
//					index_contour_left = find_contour_left_index(ContourFeatures, ra1.start, ra1.rownum);
//					//
//					ActiveContours[index_contour_left].ContourLefttailx = ra1.start - 1;
//					ActiveContours[index_contour_left].ContourLefttaily = rownum_now;
//					ActiveContours[index_contour_left].ContourLeftSubPixel.insertBack(ra1.start, rownum_now);
//					//
//					index_contour_right = find_contour_right_index(ContourFeatures, ra.end, ra.rownum);
//					//
//					ActiveContours[index_contour_left].ContourLeftheadx = ra.end + 1;
//					ActiveContours[index_contour_left].ContourLeftheady = rownum_now;
//
//					ActiveContours[index_contour_right].ContourLeftSubPixel.insertFront(ra.end + 1, rownum_now);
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
//						find_int_erase(ContourFeatures, index_contour_left);
//						//当前的最后一个活动子轮廓
//						flag = 0;
//						if (activecontournow.size() > 0) {
//							ActiveContours_temp = ActiveContours.begin();
//							for (r_iter = activecontournow.rbegin(); r_iter != activecontournow.rend(); r_iter++) {
//								if ((ActiveContours_temp + *r_iter)->IfActive == 1) {
//									activecontournow.erase(r_iter.base(), activecontournow.end());
//									flag = 1;
//									break;
//
//								}
//							}
//							if (flag == 1) {
//								ActiveContours_temp = ActiveContours_temp + activecontournow.back();
//								if (ActiveContours_temp->type == 1) {
//									ActiveContours_temp->IndexSon.push_back(index_contour_left);
//									ActiveContours_temp->IndexSon.insert(ActiveContours_temp->IndexSon.end(), left->IndexBrother.begin(), left->IndexBrother.end());
//									//
//								}
//								else {
//									ActiveContours_temp->IndexBrother.push_back(index_contour_left);
//									ActiveContours_temp->IndexBrother.insert(ActiveContours_temp->IndexBrother.end(), left->IndexBrother.begin(), left->IndexBrother.end());
//									//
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
//						//[1]处理轮廓点集
//						left->ContourLefttailx = right->ContourLefttailx;
//						left->ContourLefttaily = right->ContourLefttaily;
//						right->ContourLeftheadx = -1;
//						right->ContourLeftheady = -1;
//						//
//						left->ContourLeftSubPixel.insertBack(right->ContourLeftSubPixel);
//						right->ContourLeftSubPixel.head = nullptr;
//						//[2]处理轮廓包含关系
//						l_type = left->type;
//						r_type = right->type;
//						if (l_type == r_type) {
//							//[1]两不同的外子轮廓联结，左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟
//
//							left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
//							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
//
//						}
//						else if (r_type == 1) {
//							//[2]左轮廓的儿子成为右轮廓的兄弟，左轮廓的兄弟成为右轮廓的儿子
//
//							left->IndexSon.insert(left->IndexSon.end(), right->IndexBrother.begin(), right->IndexBrother.end());
//							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexSon.begin(), right->IndexSon.end());
//							//
//
//						}
//						else {
//							//[3]左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟，右轮廓的type值变为00
//							left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
//							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
//							//
//							//
//							left->type = 0;
//						}
//						//[3]
//						right->IfActive = -1;
//						//
//						find_int2_erase(ContourFeatures, index_contour_left, left->ContourLefttailx, left->ContourLefttaily, index_contour_right);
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
//					int valuetemp_1 = find_contour_right_index(ContourFeatures, runs_lastrow[valuetemp2].end, runs_lastrow[valuetemp2].rownum, end_thisrun.x, end_thisrun.y);
//					//
//					lastfather_end = runs_lastrow[valuetemp2].end;   //当前游程的最后一个父游程
//					//
//					ActiveContours[valuetemp_1].ContourLeftheadx = end_thisrun.x;
//					ActiveContours[valuetemp_1].ContourLeftheady = end_thisrun.y;
//					if (lastfather_end - end_now >= 1) {
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(lastfather_end + 1, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrun.x + 1, end_thisrun.y);
//
//					}
//					else if (lastfather_end - end_now <= -1) {
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(lastfather_end + 1, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrun.x + 1, end_thisrun.y);
//					}
//					else {
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrun.x + 1, end_thisrun.y);
//					}
//					//
//					activecontournow.push_back(valuetemp_1);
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
//                 //[2]找到p_left和p_right对应的轮廓索引
//				index_contour_left = find_contour_left_index(ContourFeatures, start_thisrun.x, start_thisrun.y);
//				ActiveContours[index_contour_left].ContourLeftSubPixel.insertBack(start_thisrun.x, start_thisrun.y + 1);
//				//
//				index_contour_right = find_contour_right_index(ContourFeatures, end_thisrun.x, end_thisrun.y);
//				ActiveContours[index_contour_right].ContourLeftSubPixel.insertFront(end_thisrun.x + 1, end_thisrun.y + 1);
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
//					find_int_erase(ContourFeatures, index_contour_left);
//					//当前的最后一个活动子轮廓
//					flag = 0;
//					if (activecontournow.size() > 0) {
//						ActiveContours_temp = ActiveContours.begin();
//						for (r_iter = activecontournow.rbegin(); r_iter != activecontournow.rend(); r_iter++) {
//							if ((ActiveContours_temp + *r_iter)->IfActive == 1) {
//								activecontournow.erase(r_iter.base(), activecontournow.end());
//								flag = 1;
//								break;
//
//							}
//						}
//						if (flag == 1) {
//							ActiveContours_temp = ActiveContours_temp + activecontournow.back();
//							if (ActiveContours_temp->type == 1) {
//								ActiveContours_temp->IndexBrother.push_back(index_contour_left);
//								ActiveContours_temp->IndexBrother.insert(ActiveContours_temp->IndexBrother.end(), left->IndexBrother.begin(), left->IndexBrother.end());
//								//
//
//							}
//							else {
//								ActiveContours_temp->IndexSon.push_back(index_contour_left);
//								ActiveContours_temp->IndexSon.insert(ActiveContours_temp->IndexSon.end(), left->IndexBrother.begin(), left->IndexBrother.end());
//								//
//							}
//						}
//					}
//
//				}
//				else {
//					//【-------------------------------------------------轮廓连接合并------------------------------------------------】
//					//不互相指向(将左轮廓并入右轮廓)
//					//不互相指向(将右轮廓并入左轮廓)
//					left = ActiveContours.begin() + index_contour_left;
//					right = ActiveContours.begin() + index_contour_right;
//					//[1]处理轮廓
//					left->ContourLefttailx = right->ContourLefttailx;
//					left->ContourLefttaily = right->ContourLefttaily;
//					right->ContourLeftheadx = -1;
//					right->ContourLeftheady = -1;
//					//
//					left->ContourLeftSubPixel.insertBack(right->ContourLeftSubPixel);
//					right->ContourLeftSubPixel.head = nullptr;
//					//[2]处理包含关系
//					l_type = left->type;
//					r_type = right->type;
//					if (l_type == r_type) {
//						//[1]两不同的内子轮廓联结，左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟
//
//						left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
//						left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
//						//
//
//					}
//					else if (r_type == 0) {
//						//[2]左轮廓的儿子成为右轮廓的兄弟，左轮廓的兄弟成为右轮廓的儿子
//						left->IndexBrother.insert(left->IndexBrother.end(), right->IndexSon.begin(), right->IndexSon.end());
//						left->IndexSon.insert(left->IndexSon.end(), right->IndexBrother.begin(), right->IndexBrother.end());
//						//
//					}
//
//					else {   //if (r_type == 0 && l_type == 1)
//						////[3]左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟，右轮廓的type值变为1
//
//						left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
//						left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
//						//
//						left->type = 1;
//					}
//					//[3]
//					right->IfActive = -1;
//					//right->clear();
//					//更新轮廓端点列表index_contour_right
//					find_int2_erase(ContourFeatures, index_contour_left, left->ContourLefttailx, left->ContourLefttaily, index_contour_right);
//				}
//			}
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
//			element.ContourLeftSubPixel.releaseContoursLinkedList();
//			continue;
//		}
//		//[2-2]
//		//实现1
//		b = element.ContourLeftSubPixel.Size;
//		contours[indextemp].resize(b);
//		//实现2
//		j = 0;
//		while (element.ContourLeftSubPixel.head) {
//			contours[indextemp][j].x = element.ContourLeftSubPixel.head->datax + offset_x;
//			contours[indextemp][j].y = element.ContourLeftSubPixel.head->datay + offset_y;
//			//
//			Nodecontour_int* temp = element.ContourLeftSubPixel.head;
//			element.ContourLeftSubPixel.head = temp->next;
//			element.ContourLeftSubPixel.Size--;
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
//		for (int&element1 : element.IndexSon) {
//			FatherIndex[LabelMap_ori_to_now[element1]] = indextemp;
//			SonIndex[indextemp].push_back(LabelMap_ori_to_now[element1]);
//		}
//		indextemp++;
//	}
//
//
//	areas.resize(contours.size());
//	for (int i = 0; i < contours.size();i++) {
//		areas[i] = cv::contourArea(contours[i]);
//	}
//	return;
//}




//【目前的稳定版本】支持设置最大轮廓个数，个数达到某个阈值直接退出（vector存储子轮廓索引和兄弟轮廓索引）

void Getcontours::GetContoursByRuns(cv::Mat& ImageThresh, vector<vector<cv::Point>>& contours, vector<double>& areas, vector<int>& ConnectLabel, vector<int>& FatherIndex, vector<vector<int>>& SonIndex, int offset_x, int offset_y, int numthresh) {


	/////////////【0.清空结果】
	//contours.clear();
	//ConnectLabel.clear();
	//FatherIndex.clear();
	int ImageThreshRows_1 = ImageThresh.rows - 1;
	int ImageThreshCols_1 = ImageThresh.cols - 1;

	/////////////【1.预处理】
	//[1]创建活动子轮廓数组           //定义一个用来遍历轮廓集合用的头指针
	std::vector<ContourNew> ActiveContours;
	std::vector<int> activecontournow;
	//
	vector<contourFeature> ContourFeatures;
	//临时变量
	int runstarttemp = 0;
	int start_thisrunx, start_thisruny, end_thisrunx, end_thisruny;
	int l_type, r_type;
	vector<int>::iterator vt_iter;
	int valuetemp, valuetemp1, valuetemp2;  //临时值
	int firstfather___start, lastfather_end;
	int start_now_sub1, end_now_add1;

	/////////////【2.遍历全图获取图象上的全部游程】
	std::vector<std::vector<Run>> runs(ImageThresh.rows);       //行数---该行的所有游程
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
				runs[r].push_back(Run(runstarttemp, c, r));
				flag = 0;
				continue;
			}
			//【情况3】如果当前为0，结束一个run并保存
			if (flag == 1 && graynow == 0) {
				//保存游程
				runs[r].push_back(Run(runstarttemp, c - 1, r));
				flag = 0;
				continue;
			}

		}
	}

	/////////////【3.分析上下两行之间的游程相互关系并生成轮廓】
	std::vector<Run> runs_lastrow = {};
	std::vector<Run> runs_thisrow = {};
	std::vector<Run> runs_nextrow = runs[0];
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
			start_thisrunx = start_now;
			start_thisruny = rownum_now;
			end_thisrunx = end_now;
			end_thisruny = rownum_now;
			//
			start_now_sub1 = start_now - 1;
			end_now_add1 = end_now + 1;


			//【2-1】找出上一行游程中与当前游程有交集的部分
			index_intersectionwithlast.clear();
			//[实现1]
			int j = -1;
			for (Run& element : runs_lastrow) {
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
			for (Run& element : runs_nextrow) {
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

			//[3-2]无父子轮廓(当前游程与上一行无交集)
			if (index_intersectionwithlast.size() == 0) {
				//【!!!】无父子轮廓：当前行未在上一行中中找到与其连通的游程
					//【-------------------------------------------------创建外轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				 //[1]创建一对外轮廓
				ContourNew contournew;
				contournew.ContourLeftheadx = end_thisrunx;
				contournew.ContourLeftheady = end_thisruny;
				contournew.ContourLefttailx = start_thisrunx;
				contournew.ContourLefttaily = start_thisruny;
				//
				contournew.ContourLeftSubPixel.Size = 0;
				contournew.ContourLeftSubPixel.insertBack__(end_thisrunx + 1, end_thisruny);
				contournew.ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);

				contournew.IfActive = 1;
				contournew.type = 1;
				//
				//contournew.IndexBrother.Size = 0;
				//contournew.IndexSon.Size = 0;
				//
				activecontournow.push_back(ActiveContours.size());
				ContourFeatures.emplace_back(start_thisrunx, start_thisruny, end_thisrunx, end_thisruny, ActiveContours.size());
				//
				ActiveContours.push_back(contournew);
			}



			//[3-1]分叉联通
			if (index_intersectionwithnext.size() > 1) {
				//【!!!】分叉联通：父游程在子游程行中找到多个与其联通的游程
				//【-------------------------------------------------创建内轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				for (int j = 0; j < index_intersectionwithnext.size() - 1; j++) {
					ContourNew contournew;
					//
					Run& rj = runs_nextrow[index_intersectionwithnext[j]];
					Run& rj1 = runs_nextrow[index_intersectionwithnext[j + 1]];
					//
					contournew.ContourLeftheadx = rj.end;
					contournew.ContourLeftheady = rj.rownum;
					contournew.ContourLefttailx = rj1.start;
					contournew.ContourLefttaily = rj1.rownum;
					//
					contournew.ContourLeftSubPixel.Size = 0;
					contournew.ContourLeftSubPixel.insertBack__(rj.end + 1, rj.rownum + 1);
					contournew.ContourLeftSubPixel.insertBack(rj.end + 1, rownum_now + 1);
					contournew.ContourLeftSubPixel.insertBack(rj1.start, rownum_now + 1);
					contournew.ContourLeftSubPixel.insertBack(rj1.start, rownum_now + 2);
					//
					//contournew.IndexBrother.Size = 0;
					//contournew.IndexSon.Size = 0;
					//
					contournew.IfActive = 1;
					contournew.type = 0;               //定义为内轮廓
					//
					activecontournow.push_back(ActiveContours.size());
					ContourFeatures.emplace_back(contournew.ContourLefttailx, contournew.ContourLefttaily, contournew.ContourLeftheadx, contournew.ContourLeftheady, ActiveContours.size());
					//
					ActiveContours.push_back(contournew);
				}
			}








			//[3-3]初始连通（当前游程第一个交集的上一行游程，也与本游程第一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast[0];
				if (index_intersectionwithnext___last[valuetemp2 * 2] == i) {
					int valuetemp_1 = find_contour_left_index(ContourFeatures, runs_lastrow[valuetemp2].start, runs_lastrow[valuetemp2].rownum, start_thisrunx, start_thisruny);
					//
					firstfather___start = runs_lastrow[valuetemp2].start;
					//
					ActiveContours[valuetemp_1].ContourLefttailx = start_thisrunx;
					ActiveContours[valuetemp_1].ContourLefttaily = start_thisruny;
					//
					if (firstfather___start - start_now >= 1) {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(firstfather___start, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
					}
					else if (firstfather___start - start_now <= -1) {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(firstfather___start, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
					}
					//
					activecontournow.push_back(valuetemp_1);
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
					//[1]
					Run& ra = runs_lastrow[index_intersectionwithlast[a]];
					Run& ra1 = runs_lastrow[index_intersectionwithlast[a + 1]];


					//[2]找到当前交汇连通对应的左轮廓和右轮廓
					index_contour_left = find_contour_left_index(ContourFeatures, ra1.start, ra1.rownum);
					//
					ActiveContours[index_contour_left].ContourLefttailx = ra1.start - 1;
					ActiveContours[index_contour_left].ContourLefttaily = rownum_now;
					ActiveContours[index_contour_left].ContourLeftSubPixel.insertBack(ra1.start, rownum_now);
					//
					index_contour_right = find_contour_right_index(ContourFeatures, ra.end, ra.rownum);
					//
					ActiveContours[index_contour_left].ContourLeftheadx = ra.end + 1;
					ActiveContours[index_contour_left].ContourLeftheady = rownum_now;

					ActiveContours[index_contour_right].ContourLeftSubPixel.insertFront(ra.end + 1, rownum_now);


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
						find_int_erase(ContourFeatures, index_contour_left);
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


						//【新增判断已完结轮廓个数】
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
						//[1]处理轮廓点集
						left->ContourLefttailx = right->ContourLefttailx;
						left->ContourLefttaily = right->ContourLefttaily;
						right->ContourLeftheadx = -1;
						right->ContourLeftheady = -1;
						//
						left->ContourLeftSubPixel.insertBack(right->ContourLeftSubPixel);
						right->ContourLeftSubPixel.head = nullptr;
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
						find_int2_erase(ContourFeatures, index_contour_left, left->ContourLefttailx, left->ContourLefttaily, index_contour_right);
					}

				}
			}



			//【新增判断已完结轮廓个数】
			if (DoneCount >= numthresh) {
				break;
			}

			//timeins2 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
			//start = static_cast<double>(getTickCount());



			//[3-5]终止连通（当前游程最后一个交集的上一行游程，也与本游程最后一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast.back();
				if (index_intersectionwithnext___last[valuetemp2 * 2 + 1] == i) {
					int valuetemp_1 = find_contour_right_index(ContourFeatures, runs_lastrow[valuetemp2].end, runs_lastrow[valuetemp2].rownum, end_thisrunx, end_thisruny);
					//
					lastfather_end = runs_lastrow[valuetemp2].end;   //当前游程的最后一个父游程
					//
					ActiveContours[valuetemp_1].ContourLeftheadx = end_thisrunx;
					ActiveContours[valuetemp_1].ContourLeftheady = end_thisruny;
					if (lastfather_end - end_now >= 1) {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(lastfather_end + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);

					}
					else if (lastfather_end - end_now <= -1) {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(lastfather_end + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);
					}
					//
					activecontournow.push_back(valuetemp_1);
				}

			}



			//timeins3 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
			//start = static_cast<double>(getTickCount());




			//[3-6]无子父轮廓（当前游程与下一行游程无交集）
			if (index_intersectionwithnext.size() == 0) {
				/*【子轮廓联结】*/
				 //[2]找到p_left和p_right对应的轮廓索引
				index_contour_left = find_contour_left_index(ContourFeatures, start_thisrunx, start_thisruny);
				ActiveContours[index_contour_left].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny + 1);
				//
				index_contour_right = find_contour_right_index(ContourFeatures, end_thisrunx, end_thisruny);
				ActiveContours[index_contour_right].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny + 1);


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
					find_int_erase(ContourFeatures, index_contour_left);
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



					//【新增判断已完结轮廓个数】
					if (DoneCount >= numthresh) {
						break;
					}
				}
				else {
					//【-------------------------------------------------轮廓连接合并------------------------------------------------】
					//不互相指向(将左轮廓并入右轮廓)
					//不互相指向(将右轮廓并入左轮廓)
					left = ActiveContours.begin() + index_contour_left;
					right = ActiveContours.begin() + index_contour_right;
					//[1]处理轮廓
					left->ContourLefttailx = right->ContourLefttailx;
					left->ContourLefttaily = right->ContourLefttaily;
					right->ContourLeftheadx = -1;
					right->ContourLeftheady = -1;
					//
					left->ContourLeftSubPixel.insertBack(right->ContourLeftSubPixel);
					right->ContourLeftSubPixel.head = nullptr;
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
					find_int2_erase(ContourFeatures, index_contour_left, left->ContourLefttailx, left->ContourLefttaily, index_contour_right);
				}
			}



			//【新增判断已完结轮廓个数】
			if (DoneCount >= numthresh) {
				break;
			}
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
			element.ContourLeftSubPixel.releaseContoursLinkedList();
			continue;
		}
		//[2-2]
		//实现1
		b = element.ContourLeftSubPixel.Size;
		contours[indextemp].resize(b);
		//实现2
		j = 0;
		while (element.ContourLeftSubPixel.head) {
			contours[indextemp][j].x = element.ContourLeftSubPixel.head->datax + offset_x;
			contours[indextemp][j].y = element.ContourLeftSubPixel.head->datay + offset_y;
			//
			Nodecontour_int* temp = element.ContourLeftSubPixel.head;
			element.ContourLeftSubPixel.head = temp->next;
			element.ContourLeftSubPixel.Size--;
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
		for (int&element1 : element.IndexSon) {
			FatherIndex[LabelMap_ori_to_now[element1]] = indextemp;
			SonIndex[indextemp].push_back(LabelMap_ori_to_now[element1]);
		}
		indextemp++;
	}




	areas.resize(contours.size());
	for (int i = 0; i < contours.size(); i++) {
		areas[i] = cv::contourArea(contours[i]);
	}
	return;
	return;
}








//【基本稳定0410】


//void Getcontours::GetContoursByRuns(Mat& ImageThresh, vector<vector<cv::Point>>& contours, vector<vector<cv::Point>>& contours_bounding, vector<double>& areas, vector<int>& ConnectLabel, vector<int>& FatherIndex, vector<vector<int>>& SonIndex, int offset_x, int offset_y, int numthresh) {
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
//	std::vector<ContourNewRuns> ActiveContours;
//	std::vector<int> activecontournow;
//	//
//	vector<contourFeature> ContourFeatures;
//	//临时变量
//	int runstarttemp = 0;
//	int start_thisrunx, start_thisruny, end_thisrunx, end_thisruny;
//	int l_type, r_type;
//	vector<int>::iterator vt_iter;
//	int valuetemp, valuetemp1, valuetemp2;  //临时值
//	int firstfather___start, lastfather_end;
//	int start_now_sub1, end_now_add1;
//
//	/////////////【2.遍历全图获取图象上的全部游程】
//	std::vector<std::vector<Run>> runs(ImageThresh.rows);       //行数---该行的所有游程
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
//				runs[r].push_back(Run(runstarttemp, c, r));
//				flag = 0;
//				continue;
//			}
//			//【情况3】如果当前为0，结束一个run并保存
//			if (flag == 1 && graynow == 0) {
//				//保存游程
//				runs[r].push_back(Run(runstarttemp, c - 1, r));
//				flag = 0;
//				continue;
//			}
//
//		}
//	}
//
//	/////////////【3.分析上下两行之间的游程相互关系并生成轮廓】
//	std::vector<Run> runs_lastrow = {};
//	std::vector<Run> runs_thisrow = {};
//	std::vector<Run> runs_nextrow = runs[0];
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
//	std::vector<ContourNewRuns>::iterator ActiveContours_temp, left, right;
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
//			start_thisrunx = start_now;
//			start_thisruny = rownum_now;
//			end_thisrunx = end_now;
//			end_thisruny = rownum_now;
//			//
//			start_now_sub1 = start_now - 1;
//			end_now_add1 = end_now + 1;
//
//
//			//【2-1】找出上一行游程中与当前游程有交集的部分
//			index_intersectionwithlast.clear();
//			//[实现1]
//			int j = -1;
//			for (Run& element : runs_lastrow) {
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
//			for (Run& element : runs_nextrow) {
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
//
//			//[3-2]无父子轮廓(当前游程与上一行无交集)
//			if (index_intersectionwithlast.size() == 0) {
//				//【!!!】无父子轮廓：当前行未在上一行中中找到与其连通的游程
//					//【-------------------------------------------------创建外轮廓------------------------------------------------】
//				/*【子轮廓创建】*/
//				 //[1]创建一对外轮廓
//				ContourNewRuns contournew;
//				//
//				//
//				contournew.ContourLeftheadx = end_thisrunx;
//				contournew.ContourLeftheady = end_thisruny;
//				contournew.ContourLefttailx = start_thisrunx;
//				contournew.ContourLefttaily = start_thisruny;
//				//
//				contournew.ContourLeftSubPixel.Size = 0;
//				contournew.ContourLeftSubPixel.insertBack__(end_thisrunx + 1, end_thisruny);
//				contournew.ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
//				//
//				contournew.ContourLeftbounding.Size = 0;
//				contournew.ContourLeftbounding.insertBack__(end_thisrunx, end_thisruny);
//				contournew.ContourLeftbounding.insertBack__(start_thisrunx, end_thisruny);
//				//
//				contournew.IfActive = 1;
//				contournew.type = 1;
//				//
//				//contournew.IndexBrother.Size = 0;
//				//contournew.IndexSon.Size = 0;
//				//
//				activecontournow.push_back(ActiveContours.size());
//				ContourFeatures.emplace_back(start_thisrunx, start_thisruny, end_thisrunx, end_thisruny, ActiveContours.size());
//				//
//				ActiveContours.push_back(contournew);
//			}
//
//
//
//			//[3-1]分叉联通
//			if (index_intersectionwithnext.size() > 1) {
//				//【!!!】分叉联通：父游程在子游程行中找到多个与其联通的游程
//				//【-------------------------------------------------创建内轮廓------------------------------------------------】
//				/*【子轮廓创建】*/
//				for (int j = 0; j < index_intersectionwithnext.size() - 1; j++) {
//					ContourNewRuns contournew;
//					//
//					Run& rj = runs_nextrow[index_intersectionwithnext[j]];
//					Run& rj1 = runs_nextrow[index_intersectionwithnext[j + 1]];
//					//
//					//
//					contournew.ContourLeftheadx = rj.end;
//					contournew.ContourLeftheady = rj.rownum;
//					contournew.ContourLefttailx = rj1.start;
//					contournew.ContourLefttaily = rj1.rownum;
//					//
//					contournew.ContourLeftSubPixel.Size = 0;
//					contournew.ContourLeftSubPixel.insertBack__(rj.end + 1, rj.rownum + 1);
//					contournew.ContourLeftSubPixel.insertBack(rj.end + 1, rownum_now + 1);
//					contournew.ContourLeftSubPixel.insertBack(rj1.start, rownum_now + 1);
//					contournew.ContourLeftSubPixel.insertBack(rj1.start, rownum_now + 2);
//					//
//					contournew.ContourLeftbounding.Size = 0;
//					contournew.ContourLeftbounding.insertBack__(rj.end, rj1.rownum);
//					contournew.ContourLeftbounding.insertBack__(rj1.start, rj1.rownum);
//					//
//					//contournew.IndexBrother.Size = 0;
//					//contournew.IndexSon.Size = 0;
//					//
//					contournew.IfActive = 1;
//					contournew.type = 0;               //定义为内轮廓
//					//
//					activecontournow.push_back(ActiveContours.size());
//					ContourFeatures.emplace_back(contournew.ContourLefttailx, contournew.ContourLefttaily, contournew.ContourLeftheadx, contournew.ContourLeftheady, ActiveContours.size());
//					//
//					ActiveContours.push_back(contournew);
//				}
//			}
//
//
//
//
//
//
//
//
//			//[3-3]初始连通（当前游程第一个交集的上一行游程，也与本游程第一个交集）
//			if (index_intersectionwithlast.size() >= 1) {
//				valuetemp2 = index_intersectionwithlast[0];
//				if (index_intersectionwithnext___last[valuetemp2 * 2] == i) {
//					int valuetemp_1 = find_contour_left_index(ContourFeatures, runs_lastrow[valuetemp2].start, runs_lastrow[valuetemp2].rownum, start_thisrunx, start_thisruny);
//					//
//					firstfather___start = runs_lastrow[valuetemp2].start;
//					//
//					ActiveContours[valuetemp_1].ContourLefttailx = start_thisrunx;
//					ActiveContours[valuetemp_1].ContourLefttaily = start_thisruny;
//					//
//					if (firstfather___start - start_now >= 1) {
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(firstfather___start, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
//						//
//						if (firstfather___start - start_now > 1) {
//							ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(firstfather___start - 1, rownum_now);
//							ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(firstfather___start - 1, rownum_now);
//						}
//						ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx, rownum_now);
//					}
//					else if (firstfather___start - start_now <= -1) {
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(firstfather___start, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
//						//
//						if (firstfather___start - start_now < -1) {
//							ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx - 1, rownum_now - 1);
//							ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx - 1, rownum_now - 1);
//						}
//						ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx, start_thisruny);
//					}
//					else {
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
//						//
//						ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx, start_thisruny);
//					}
//					//
//					activecontournow.push_back(valuetemp_1);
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
//					//[1]
//					Run& ra = runs_lastrow[index_intersectionwithlast[a]];
//					Run& ra1 = runs_lastrow[index_intersectionwithlast[a + 1]];
//
//
//					//[2]找到当前交汇连通对应的左轮廓和右轮廓
//					index_contour_left = find_contour_left_index(ContourFeatures, ra1.start, ra1.rownum);
//					//
//					ActiveContours[index_contour_left].ContourLefttailx = ra1.start - 1;
//					ActiveContours[index_contour_left].ContourLefttaily = rownum_now;
//					ActiveContours[index_contour_left].ContourLeftSubPixel.insertBack(ra1.start, rownum_now);
//					//
//					index_contour_right = find_contour_right_index(ContourFeatures, ra.end, ra.rownum);
//					//
//					ActiveContours[index_contour_left].ContourLeftheadx = ra.end + 1;
//					ActiveContours[index_contour_left].ContourLeftheady = rownum_now;
//					//
//					ActiveContours[index_contour_right].ContourLeftSubPixel.insertFront(ra.end + 1, rownum_now);
//					//
//
//
//					ActiveContours[index_contour_left].ContourLeftbounding.insertBack(ra1.start - 1, rownum_now);
//					ActiveContours[index_contour_right].ContourLeftbounding.insertFront(ra.end + 1, rownum_now);
//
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
//						//
//						DoneCount++;
//						//
//						find_int_erase(ContourFeatures, index_contour_left);
//						//当前的最后一个活动子轮廓
//						flag = 0;
//						if (activecontournow.size() > 0) {
//							ActiveContours_temp = ActiveContours.begin();
//							for (r_iter = activecontournow.rbegin(); r_iter != activecontournow.rend(); r_iter++) {
//								if ((ActiveContours_temp + *r_iter)->IfActive == 1) {
//									activecontournow.erase(r_iter.base(), activecontournow.end());
//									flag = 1;
//									break;
//								}
//							}
//							if (flag == 1) {
//								ActiveContours_temp = ActiveContours_temp + activecontournow.back();
//								if (ActiveContours_temp->type == 1) {
//									ActiveContours_temp->IndexSon.push_back(index_contour_left);
//									ActiveContours_temp->IndexSon.insert(ActiveContours_temp->IndexSon.end(), left->IndexBrother.begin(), left->IndexBrother.end());
//									//
//								}
//								else {
//									ActiveContours_temp->IndexBrother.push_back(index_contour_left);
//									ActiveContours_temp->IndexBrother.insert(ActiveContours_temp->IndexBrother.end(), left->IndexBrother.begin(), left->IndexBrother.end());
//									//
//								}
//							}
//						}
//
//
//						//【新增判断已完结轮廓个数】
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
//						left->ContourLefttailx = right->ContourLefttailx;
//						left->ContourLefttaily = right->ContourLefttaily;
//						right->ContourLeftheadx = -1;
//						right->ContourLeftheady = -1;
//						//
//						left->ContourLeftSubPixel.insertBack(right->ContourLeftSubPixel);
//						//
//						left->ContourLeftbounding.insertBack(right->ContourLeftbounding);
//						//
//						right->ContourLeftSubPixel.head = nullptr;
//						//[2]处理轮廓包含关系
//						l_type = left->type;
//						r_type = right->type;
//						if (l_type == r_type) {
//							//[1]两不同的外子轮廓联结，右轮廓的儿子和兄弟分别成为左轮廓的儿子和兄弟
//
//							left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
//							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
//							//
//						}
//						else if (r_type == 1) {
//							//[2]右轮廓的儿子成为左轮廓的兄弟，右轮廓的兄弟成为左轮廓的儿子
//							left->IndexSon.insert(left->IndexSon.end(), right->IndexBrother.begin(), right->IndexBrother.end());
//							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexSon.begin(), right->IndexSon.end());
//							//
//						}
//						else {
//							//[3]右轮廓的儿子和兄弟分别成为左轮廓的儿子和兄弟，左轮廓的type值变为00
//							left->IndexBrother.insert(left->IndexBrother.end(), left->IndexSon.begin(), left->IndexSon.end());
//							left->IndexSon.clear();
//							//
//							left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
//							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
//							//
//							left->type = 0;
//						}
//						//[3]
//						right->IfActive = -1;
//						//
//						find_int2_erase(ContourFeatures, index_contour_left, left->ContourLefttailx, left->ContourLefttaily, index_contour_right);
//					}
//
//				}
//			}
//
//
//
//			//【新增判断已完结轮廓个数】
//			if (DoneCount >= numthresh) {
//				break;
//			}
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
//					int valuetemp_1 = find_contour_right_index(ContourFeatures, runs_lastrow[valuetemp2].end, runs_lastrow[valuetemp2].rownum, end_thisrunx, end_thisruny);
//					//
//					lastfather_end = runs_lastrow[valuetemp2].end;   //当前游程的最后一个父游程
//					//
//					ActiveContours[valuetemp_1].ContourLeftheadx = end_thisrunx;
//					ActiveContours[valuetemp_1].ContourLeftheady = end_thisruny;
//					//
//					//
//					if (lastfather_end - end_now >= 1) {
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(lastfather_end + 1, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);
//						//
//						if (lastfather_end - end_now>1) {
//							ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx + 1, rownum_now - 1);
//							ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx + 1, rownum_now - 1);
//						}
//						ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx, end_thisruny);
//					}
//					else if (lastfather_end - end_now <= -1) {
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(lastfather_end + 1, rownum_now);
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);
//						//
//						if (lastfather_end - end_now < -1) {
//							ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(lastfather_end + 1, rownum_now);
//							ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(lastfather_end + 1, rownum_now);
//						}
//						ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx, rownum_now);
//					}
//					else {
//						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);
//						//
//						ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx, end_thisruny);
//					}
//					//
//					activecontournow.push_back(valuetemp_1);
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
//				 //[2]找到p_left和p_right对应的轮廓索引
//				index_contour_left = find_contour_left_index(ContourFeatures, start_thisrunx, start_thisruny);
//				ActiveContours[index_contour_left].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny + 1);
//				//
//				index_contour_right = find_contour_right_index(ContourFeatures, end_thisrunx, end_thisruny);
//				ActiveContours[index_contour_right].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny + 1);
//
//
//				//
//				ActiveContours[index_contour_left].ContourLeftbounding.insertBack(start_thisrunx, start_thisruny);
//				ActiveContours[index_contour_right].ContourLeftbounding.insertFront(end_thisrunx, end_thisruny);
//
//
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
//					find_int_erase(ContourFeatures, index_contour_left);
//					//当前的最后一个活动子轮廓
//					flag = 0;
//					if (activecontournow.size() > 0) {
//						ActiveContours_temp = ActiveContours.begin();
//						for (r_iter = activecontournow.rbegin(); r_iter != activecontournow.rend(); r_iter++) {
//							if ((ActiveContours_temp + *r_iter)->IfActive == 1) {
//								activecontournow.erase(r_iter.base(), activecontournow.end());
//								flag = 1;
//								break;
//
//							}
//						}
//						if (flag == 1) {
//							//
//							int test = activecontournow.back();
//							//
//							ActiveContours_temp = ActiveContours_temp + activecontournow.back();
//							if (ActiveContours_temp->type == 1) {
//								ActiveContours_temp->IndexBrother.push_back(index_contour_left);
//								ActiveContours_temp->IndexBrother.insert(ActiveContours_temp->IndexBrother.end(), left->IndexBrother.begin(), left->IndexBrother.end());
//								//
//
//							}
//							else {
//								ActiveContours_temp->IndexSon.push_back(index_contour_left);
//								ActiveContours_temp->IndexSon.insert(ActiveContours_temp->IndexSon.end(), left->IndexBrother.begin(), left->IndexBrother.end());
//								//
//							}
//						}
//					}
//
//
//
//					//【新增判断已完结轮廓个数】
//					if (DoneCount >= numthresh) {
//						break;
//					}
//				}
//				else {
//					//【-------------------------------------------------轮廓连接合并------------------------------------------------】
//					//不互相指向(将左轮廓并入右轮廓)
//					//不互相指向(将右轮廓并入左轮廓)
//					left = ActiveContours.begin() + index_contour_left;
//					right = ActiveContours.begin() + index_contour_right;
//					//[1]处理轮廓
//					left->ContourLefttailx = right->ContourLefttailx;
//					left->ContourLefttaily = right->ContourLefttaily;
//					right->ContourLeftheadx = -1;
//					right->ContourLeftheady = -1;
//					//
//					left->ContourLeftSubPixel.insertBack(right->ContourLeftSubPixel);
//					//
//					left->ContourLeftbounding.insertBack(right->ContourLeftbounding);
//					//
//					right->ContourLeftSubPixel.head = nullptr;
//					//[2]处理包含关系
//					l_type = left->type;
//					r_type = right->type;
//					if (l_type == r_type) {
//						//[1]两不同的内子轮廓联结，左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟
//
//						left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
//						left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
//						//
//					}
//					else if (r_type == 0) {
//						//[2]左轮廓的儿子成为右轮廓的兄弟，左轮廓的兄弟成为右轮廓的儿子
//						left->IndexBrother.insert(left->IndexBrother.end(), right->IndexSon.begin(), right->IndexSon.end());
//						left->IndexSon.insert(left->IndexSon.end(), right->IndexBrother.begin(), right->IndexBrother.end());
//						//
//					}
//
//					else {   //if (r_type == 0 && l_type == 1)
//						////[3]左轮廓的儿子和兄弟分别成为右轮廓的儿子和兄弟，右轮廓的type值变为1
//						left->IndexBrother.insert(left->IndexBrother.end(), left->IndexSon.begin(), left->IndexSon.end());
//						left->IndexSon.clear();
//						//
//						left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
//						left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
//						//
//						left->type = 1;
//					}
//					//[3]
//					right->IfActive = -1;
//					//right->clear();
//					//更新轮廓端点列表index_contour_right
//					find_int2_erase(ContourFeatures, index_contour_left, left->ContourLefttailx, left->ContourLefttaily, index_contour_right);
//				}
//			}
//
//
//
//			//【新增判断已完结轮廓个数】
//			if (DoneCount >= numthresh) {
//				break;
//			}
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
//	contours_bounding = vector<vector<cv::Point>>(DoneCount);
//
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
//	for (ContourNewRuns&element : ActiveContours) {
//		valuetemp++;
//		//[2-1]
//		if (element.IfActive == -1) {
//			element.ContourLeftSubPixel.releaseContoursLinkedList();
//			//element.ContourLeftbounding.releaseContoursLinkedList();
//			continue;
//		}
//		//[2-2]
//		//实现1
//		b = element.ContourLeftSubPixel.Size;
//		contours[indextemp].resize(b);
//		j = 0;
//		while (element.ContourLeftSubPixel.head) {
//			contours[indextemp][j].x = element.ContourLeftSubPixel.head->datax + offset_x;
//			contours[indextemp][j].y = element.ContourLeftSubPixel.head->datay + offset_y;
//			//
//			Nodecontour_int* temp = element.ContourLeftSubPixel.head;
//			element.ContourLeftSubPixel.head = temp->next;
//			element.ContourLeftSubPixel.Size--;
//			if (temp->prev) {
//				temp->prev = nullptr;
//			}
//			delete temp;
//			temp = nullptr;
//			j++;
//		}
//		//实现1
//		b = element.ContourLeftbounding.Size;
//		contours_bounding[indextemp].resize(b);
//		j = 0;
//		while (element.ContourLeftbounding.head) {
//			contours_bounding[indextemp][j].x = element.ContourLeftbounding.head->datax + offset_x;
//			contours_bounding[indextemp][j].y = element.ContourLeftbounding.head->datay + offset_y;
//			//
//			Nodecontour_int* temp = element.ContourLeftbounding.head;
//			element.ContourLeftbounding.head = temp->next;
//			element.ContourLeftbounding.Size--;
//			if (temp->prev) {
//				temp->prev = nullptr;
//			}
//			delete temp;
//			temp = nullptr;
//			j++;
//		}
//		//
//		if (contours[indextemp].size() > 1 && contours[indextemp].back() == contours[indextemp].front()) {
//			contours[indextemp].pop_back();
//		}
//		ConnectLabel[indextemp] = element.type;
//		//
//		//[4]其他中间结果赋值
//		for (int&element1 : element.IndexSon) {
//			FatherIndex[LabelMap_ori_to_now[element1]] = indextemp;
//			SonIndex[indextemp].push_back(LabelMap_ori_to_now[element1]);
//		}
//		indextemp++;
//	}
//
//
//
//
//	areas.resize(contours.size());
//	for (int i = 0; i < contours.size(); i++) {
//		areas[i] = cv::contourArea(contours[i]);
//	}
//	return;
//}







static double contourAreacv(contour& contour)
{
	int npoints = contour.contourlength;
	if (npoints == 0) {
		return 0.;
	}
	//
	double a00 = 0;
	ccInsPoint prev(contour.contour[npoints - 1]);

	for (int i = 0; i < npoints; i++)
	{
		ccInsPoint p(contour.contour[i]);
		a00 += (double)prev.X * p.Y - (double)prev.Y * p.X;
		prev = p;
	}

	a00 *= 0.5;
	return fabs(a00);
}






void Getcontours::GetContoursByRuns(cv::Mat& ImageThresh, vector<contour>& contours, vector<contour>& contours_bounding, vector<double>& areas, vector<int>& ConnectLabel, vector<int>& FatherIndex, vector<vector<int>>& SonIndex, int offset_x, int offset_y, int numthresh) {


	start = static_cast<double>(cv::getTickCount());


	/////////////【0.清空结果】
	//contours.clear();
	//ConnectLabel.clear();
	//FatherIndex.clear();
	int ImageThreshRows_1 = ImageThresh.rows - 1;
	int ImageThreshCols_1 = ImageThresh.cols - 1;

	/////////////【1.预处理】
	//[1]创建活动子轮廓数组           //定义一个用来遍历轮廓集合用的头指针
	std::vector<ContourNewRuns> ActiveContours;
	std::vector<int> activecontournow;
	//
	vector<contourFeature> ContourFeatures;
	//临时变量
	int runstarttemp = 0;
	int start_thisrunx, start_thisruny, end_thisrunx, end_thisruny;
	int l_type, r_type;
	vector<int>::iterator vt_iter;
	int valuetemp, valuetemp1, valuetemp2;  //临时值
	int firstfather___start, lastfather_end;
	int start_now_sub1, end_now_add1;

	/////////////【2.遍历全图获取图象上的全部游程】
	std::vector<std::vector<Run>> runs(ImageThresh.rows);       //行数---该行的所有游程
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
				runs[r].push_back(Run(runstarttemp, c, r));
				flag = 0;
				continue;
			}
			//【情况3】如果当前为0，结束一个run并保存
			if (flag == 1 && graynow == 0) {
				//保存游程
				runs[r].push_back(Run(runstarttemp, c - 1, r));
				flag = 0;
				continue;
			}

		}
	}



	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());


	/////////////【3.分析上下两行之间的游程相互关系并生成轮廓】
	std::vector<Run> runs_lastrow = {};
	std::vector<Run> runs_thisrow = {};
	std::vector<Run> runs_nextrow = runs[0];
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
	std::vector<ContourNewRuns>::iterator ActiveContours_temp, left, right;
	int DoneCount = 0;
	std::vector<int>::reverse_iterator r_iter;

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
			start_thisrunx = start_now;
			start_thisruny = rownum_now;
			end_thisrunx = end_now;
			end_thisruny = rownum_now;
			//
			start_now_sub1 = start_now - 1;
			end_now_add1 = end_now + 1;


			//【2-1】找出上一行游程中与当前游程有交集的部分
			index_intersectionwithlast.clear();
			//[实现1]
			int j = -1;
			for (Run& element : runs_lastrow) {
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
			for (Run& element : runs_nextrow) {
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

			//[3-2]无父子轮廓(当前游程与上一行无交集)
			if (index_intersectionwithlast.size() == 0) {
				//【!!!】无父子轮廓：当前行未在上一行中中找到与其连通的游程
					//【-------------------------------------------------创建外轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				 //[1]创建一对外轮廓
				ContourNewRuns contournew;
				//
				//
				contournew.ContourLeftheadx = end_thisrunx;
				contournew.ContourLeftheady = end_thisruny;
				contournew.ContourLefttailx = start_thisrunx;
				contournew.ContourLefttaily = start_thisruny;
				//
				contournew.ContourLeftSubPixel.Size = 0;
				contournew.ContourLeftSubPixel.insertBack__(end_thisrunx + 1, end_thisruny);
				contournew.ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
				//
				contournew.ContourLeftbounding.Size = 0;
				//for (int temp = end_thisrunx; temp >= start_thisrunx;temp--) {
				//	contournew.ContourLeftbounding.insertBack__(temp, end_thisruny);
				//}
				contournew.ContourLeftbounding.insertBack__(end_thisrunx, end_thisruny);
				contournew.ContourLeftbounding.insertBack__(start_thisrunx, end_thisruny);
				//
				contournew.IfActive = 1;
				contournew.type = 1;
				//
				//contournew.IndexBrother.Size = 0;
				//contournew.IndexSon.Size = 0;
				//
				activecontournow.push_back(ActiveContours.size());
				ContourFeatures.emplace_back(start_thisrunx, start_thisruny, end_thisrunx, end_thisruny, ActiveContours.size());
				//
				ActiveContours.push_back(contournew);
			}



			//[3-1]分叉联通
			if (index_intersectionwithnext.size() > 1) {
				//【!!!】分叉联通：父游程在子游程行中找到多个与其联通的游程
				//【-------------------------------------------------创建内轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				for (int j = 0; j < index_intersectionwithnext.size() - 1; j++) {
					ContourNewRuns contournew;
					//
					Run& rj = runs_nextrow[index_intersectionwithnext[j]];
					Run& rj1 = runs_nextrow[index_intersectionwithnext[j + 1]];
					//
					//
					contournew.ContourLeftheadx = rj.end;
					contournew.ContourLeftheady = rj.rownum;
					contournew.ContourLefttailx = rj1.start;
					contournew.ContourLefttaily = rj1.rownum;
					//
					contournew.ContourLeftSubPixel.Size = 0;
					contournew.ContourLeftSubPixel.insertBack__(rj.end + 1, rj.rownum + 1);
					contournew.ContourLeftSubPixel.insertBack(rj.end + 1, rownum_now + 1);
					contournew.ContourLeftSubPixel.insertBack(rj1.start, rownum_now + 1);
					contournew.ContourLeftSubPixel.insertBack(rj1.start, rownum_now + 2);
					//
					contournew.ContourLeftbounding.Size = 0;
					//for (int temp = rj.end; temp <= rj1.start; temp++) {
					//	contournew.ContourLeftbounding.insertBack__(temp, end_thisruny);
					//}
					contournew.ContourLeftbounding.insertBack__(rj.end, rj1.rownum);
					contournew.ContourLeftbounding.insertBack__(rj1.start, rj1.rownum);
					//
					//contournew.IndexBrother.Size = 0;
					//contournew.IndexSon.Size = 0;
					//
					contournew.IfActive = 1;
					contournew.type = 0;               //定义为内轮廓
					//
					activecontournow.push_back(ActiveContours.size());
					ContourFeatures.emplace_back(contournew.ContourLefttailx, contournew.ContourLefttaily, contournew.ContourLeftheadx, contournew.ContourLeftheady, ActiveContours.size());
					//
					ActiveContours.push_back(contournew);
				}
			}







			//[3-3]初始连通（当前游程第一个交集的上一行游程，也与本游程第一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast[0];
				if (index_intersectionwithnext___last[valuetemp2 * 2] == i) {
					int valuetemp_1 = find_contour_left_index(ContourFeatures, runs_lastrow[valuetemp2].start, runs_lastrow[valuetemp2].rownum, start_thisrunx, start_thisruny);
					//
					firstfather___start = runs_lastrow[valuetemp2].start;
					//
					ActiveContours[valuetemp_1].ContourLefttailx = start_thisrunx;
					ActiveContours[valuetemp_1].ContourLefttaily = start_thisruny;
					//
					if (firstfather___start - start_now >= 1) {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(firstfather___start, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
						//
						//for (int temp = firstfather___start+1; temp >= start_thisrunx; temp--) {
						//	ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(temp, rownum_now);
						//}

						if (firstfather___start - start_now > 1) {
							ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(firstfather___start - 1, rownum_now);
							ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(firstfather___start - 1, rownum_now);
						}
						ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx, rownum_now);
					}
					else if (firstfather___start - start_now <= -1) {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(firstfather___start, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
						//
						//for (int temp = firstfather___start+1; temp < start_thisrunx; temp++) {
						//	ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(temp, rownum_now-1);
						//}
						//ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx, start_thisruny);

						if (firstfather___start - start_now < -1) {
							ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx - 1, rownum_now - 1);
							ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx - 1, rownum_now - 1);
						}
						ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx, start_thisruny);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
						//
						ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx, start_thisruny);
					}
					//
					activecontournow.push_back(valuetemp_1);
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
					//[1]
					Run& ra = runs_lastrow[index_intersectionwithlast[a]];
					Run& ra1 = runs_lastrow[index_intersectionwithlast[a + 1]];


					//[2]找到当前交汇连通对应的左轮廓和右轮廓
					index_contour_left = find_contour_left_index(ContourFeatures, ra1.start, ra1.rownum);
					//
					ActiveContours[index_contour_left].ContourLefttailx = ra1.start - 1;
					ActiveContours[index_contour_left].ContourLefttaily = rownum_now;
					ActiveContours[index_contour_left].ContourLeftSubPixel.insertBack(ra1.start, rownum_now);
					//
					index_contour_right = find_contour_right_index(ContourFeatures, ra.end, ra.rownum);
					//
					ActiveContours[index_contour_left].ContourLeftheadx = ra.end + 1;
					ActiveContours[index_contour_left].ContourLeftheady = rownum_now;
					//
					ActiveContours[index_contour_right].ContourLeftSubPixel.insertFront(ra.end + 1, rownum_now);
					//

					//for (int temp = ra1.start-1; temp >= ra.end+1;temp--) {
					//	ActiveContours[index_contour_left].ContourLeftbounding.insertBack(temp, rownum_now);
					//}

					ActiveContours[index_contour_left].ContourLeftbounding.insertBack(ra1.start - 1, rownum_now);
					ActiveContours[index_contour_left].ContourLeftbounding.insertBack(ra1.start - 1, rownum_now);
					ActiveContours[index_contour_right].ContourLeftbounding.insertFront(ra.end + 1, rownum_now);
					ActiveContours[index_contour_right].ContourLeftbounding.insertFront(ra.end + 1, rownum_now);


					//[3]分析指向关系
					if (index_contour_left == index_contour_right) {
						//互相指向
						//【------------------------------------------------内轮廓完结------------------------------------------------】
						left = ActiveContours.begin() + index_contour_left;
						left->IfActive = 0;
						left->type = 0;
						//
						//
						DoneCount++;
						//
						find_int_erase(ContourFeatures, index_contour_left);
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


						//【新增判断已完结轮廓个数】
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
						left->ContourLefttailx = right->ContourLefttailx;
						left->ContourLefttaily = right->ContourLefttaily;
						right->ContourLeftheadx = -1;
						right->ContourLeftheady = -1;
						//
						left->ContourLeftSubPixel.insertBack(right->ContourLeftSubPixel);
						//
						left->ContourLeftbounding.insertBack(right->ContourLeftbounding);
						//
						right->ContourLeftSubPixel.head = nullptr;
						right->ContourLeftbounding.head = nullptr;
						//[2]处理轮廓包含关系
						l_type = left->type;
						r_type = right->type;
						if (l_type == r_type) {
							//[1]两不同的外子轮廓联结，右轮廓的儿子和兄弟分别成为左轮廓的儿子和兄弟

							left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
							//
						}
						else if (r_type == 1) {
							//[2]右轮廓的儿子成为左轮廓的兄弟，右轮廓的兄弟成为左轮廓的儿子
							left->IndexSon.insert(left->IndexSon.end(), right->IndexBrother.begin(), right->IndexBrother.end());
							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexSon.begin(), right->IndexSon.end());
							//
						}
						else {
							//[3]右轮廓的儿子和兄弟分别成为左轮廓的儿子和兄弟，左轮廓的type值变为00
							left->IndexBrother.insert(left->IndexBrother.end(), left->IndexSon.begin(), left->IndexSon.end());
							left->IndexSon.clear();
							//
							left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
							//
							left->type = 0;
						}
						//[3]
						right->IfActive = -1;
						//
						find_int2_erase(ContourFeatures, index_contour_left, left->ContourLefttailx, left->ContourLefttaily, index_contour_right);
					}

				}
			}



			//【新增判断已完结轮廓个数】
			if (DoneCount >= numthresh) {
				break;
			}

			//timeins2 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
			//start = static_cast<double>(getTickCount());



			//[3-5]终止连通（当前游程最后一个交集的上一行游程，也与本游程最后一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast.back();
				if (index_intersectionwithnext___last[valuetemp2 * 2 + 1] == i) {
					int valuetemp_1 = find_contour_right_index(ContourFeatures, runs_lastrow[valuetemp2].end, runs_lastrow[valuetemp2].rownum, end_thisrunx, end_thisruny);
					//
					lastfather_end = runs_lastrow[valuetemp2].end;   //当前游程的最后一个父游程
					//
					ActiveContours[valuetemp_1].ContourLeftheadx = end_thisrunx;
					ActiveContours[valuetemp_1].ContourLeftheady = end_thisruny;
					//
					//
					if (lastfather_end - end_now >= 1) {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(lastfather_end + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);
						//
						//for (int temp = lastfather_end-1; temp > end_thisrunx; temp--) {
						//	ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(temp, rownum_now - 1);
						//}
						//ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx, end_thisruny);

						if (lastfather_end - end_now > 1) {
							ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx + 1, rownum_now - 1);
							ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx + 1, rownum_now - 1);
						}
						ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx, end_thisruny);
					}
					else if (lastfather_end - end_now <= -1) {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(lastfather_end + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);
						//
						//for (int temp = lastfather_end+1; temp <= end_thisrunx; temp++) {
						//	ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(temp, rownum_now);
						//}
						if (lastfather_end - end_now < -1) {
							ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(lastfather_end + 1, rownum_now);
							ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(lastfather_end + 1, rownum_now);
						}
						ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx, rownum_now);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);
						//
						ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx, end_thisruny);
					}
					//
					activecontournow.push_back(valuetemp_1);
				}

			}



			//timeins3 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
			//start = static_cast<double>(getTickCount());




			//[3-6]无子父轮廓（当前游程与下一行游程无交集）
			if (index_intersectionwithnext.size() == 0) {
				/*【子轮廓联结】*/
				 //[2]找到p_left和p_right对应的轮廓索引
				index_contour_left = find_contour_left_index(ContourFeatures, start_thisrunx, start_thisruny);
				ActiveContours[index_contour_left].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny + 1);
				//
				index_contour_right = find_contour_right_index(ContourFeatures, end_thisrunx, end_thisruny);
				ActiveContours[index_contour_right].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny + 1);


				//for (int temp = start_thisrunx; temp <= end_thisrunx; temp++) {
				//	ActiveContours[index_contour_left].ContourLeftbounding.insertBack(temp, start_thisruny);
				//}

				//ActiveContours[index_contour_left].ContourLeftbounding.insertBack(start_thisrunx, start_thisruny);
				//ActiveContours[index_contour_right].ContourLeftbounding.insertFront(end_thisrunx, end_thisruny);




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
					find_int_erase(ContourFeatures, index_contour_left);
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
							//
							int test = activecontournow.back();
							//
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



					//【新增判断已完结轮廓个数】
					if (DoneCount >= numthresh) {
						break;
					}
				}
				else {
					//【-------------------------------------------------轮廓连接合并------------------------------------------------】
					//不互相指向(将左轮廓并入右轮廓)
					//不互相指向(将右轮廓并入左轮廓)
					left = ActiveContours.begin() + index_contour_left;
					right = ActiveContours.begin() + index_contour_right;
					//[1]处理轮廓
					left->ContourLefttailx = right->ContourLefttailx;
					left->ContourLefttaily = right->ContourLefttaily;
					right->ContourLeftheadx = -1;
					right->ContourLeftheady = -1;
					//
					left->ContourLeftSubPixel.insertBack(right->ContourLeftSubPixel);
					//
					left->ContourLeftbounding.insertBack(right->ContourLeftbounding);
					//
					right->ContourLeftSubPixel.head = nullptr;
					right->ContourLeftbounding.head = nullptr;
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
						left->IndexBrother.insert(left->IndexBrother.end(), left->IndexSon.begin(), left->IndexSon.end());
						left->IndexSon.clear();
						//
						left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
						left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
						//
						left->type = 1;
					}
					//[3]
					right->IfActive = -1;
					//right->clear();
					//更新轮廓端点列表index_contour_right
					find_int2_erase(ContourFeatures, index_contour_left, left->ContourLefttailx, left->ContourLefttaily, index_contour_right);
				}
			}



			//【新增判断已完结轮廓个数】
			if (DoneCount >= numthresh) {
				break;
			}
		}
	}






	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());







	cv::Point offset = cv::Point(offset_x, offset_y);
	/////////////【4.整理最终的轮廓结果】
	contours = vector<contour>(DoneCount);
	ConnectLabel = vector<int>(DoneCount);
	SonIndex = vector<vector<int>>(DoneCount);
	FatherIndex = vector<int>(DoneCount, -1);
	contours_bounding = vector<contour>(DoneCount);
	areas.resize(DoneCount);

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
	for (ContourNewRuns&element : ActiveContours) {
		valuetemp++;
		//[2-1]
		if (element.IfActive == -1) {
			element.ContourLeftSubPixel.releaseContoursLinkedList();
			element.ContourLeftbounding.releaseContoursLinkedList();
			continue;
		}
		//[2-2]
		//实现1
		b = element.ContourLeftSubPixel.Size;
		contours[indextemp].contourlength = b;
		contours[indextemp].contour = new ccInsPoint[b];
		j = 0;
		while (element.ContourLeftSubPixel.head) {
			contours[indextemp].contour[j].X = element.ContourLeftSubPixel.head->datax + offset_x;
			contours[indextemp].contour[j].Y = element.ContourLeftSubPixel.head->datay + offset_y;
			//
			Nodecontour_int* temp = element.ContourLeftSubPixel.head;
			element.ContourLeftSubPixel.head = temp->next;
			element.ContourLeftSubPixel.Size--;
			if (temp->prev) {
				temp->prev = nullptr;
			}
			delete temp;
			temp = nullptr;
			j++;
		}
		//
		areas[indextemp] = contourAreacv(contours[indextemp]);
		//实现1
		b = element.ContourLeftbounding.Size;
		contours_bounding[indextemp].contourlength = b;
		contours_bounding[indextemp].contour = new ccInsPoint[b];
		j = 0;
		while (element.ContourLeftbounding.head) {
			contours_bounding[indextemp].contour[j].X = element.ContourLeftbounding.head->datax + offset_x;
			contours_bounding[indextemp].contour[j].Y = element.ContourLeftbounding.head->datay + offset_y;
			//
			Nodecontour_int* temp = element.ContourLeftbounding.head;
			element.ContourLeftbounding.head = temp->next;
			element.ContourLeftbounding.Size--;
			if (temp->prev) {
				temp->prev = nullptr;
			}
			delete temp;
			temp = nullptr;
			j++;
		}
		//
		ConnectLabel[indextemp] = element.type;
		//
		//[4]其他中间结果赋值
		for (int&element1 : element.IndexSon) {
			FatherIndex[LabelMap_ori_to_now[element1]] = indextemp;
			SonIndex[indextemp].push_back(LabelMap_ori_to_now[element1]);
		}
		indextemp++;
	}

	


	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	return;
}






void Getcontours::GetContoursByRuns(cv::Mat& ImageThresh, vector<vector<cv::Point>>& contours, vector<vector<cv::Point>>& contours_bounding, vector<double>& areas, vector<int>& ConnectLabel, vector<int>& FatherIndex, vector<vector<int>>& SonIndex, int offset_x, int offset_y, int numthresh) {


	/////////////【0.清空结果】
	//contours.clear();
	//ConnectLabel.clear();
	//FatherIndex.clear();
	int ImageThreshRows_1 = ImageThresh.rows - 1;
	int ImageThreshCols_1 = ImageThresh.cols - 1;

	/////////////【1.预处理】
	//[1]创建活动子轮廓数组           //定义一个用来遍历轮廓集合用的头指针
	std::vector<ContourNewRuns> ActiveContours;
	std::vector<int> activecontournow;
	//
	vector<contourFeature> ContourFeatures;
	//临时变量
	int runstarttemp = 0;
	int start_thisrunx, start_thisruny, end_thisrunx, end_thisruny;
	int l_type, r_type;
	vector<int>::iterator vt_iter;
	int valuetemp, valuetemp1, valuetemp2;  //临时值
	int firstfather___start, lastfather_end;
	int start_now_sub1, end_now_add1;

	/////////////【2.遍历全图获取图象上的全部游程】
	std::vector<std::vector<Run>> runs(ImageThresh.rows);       //行数---该行的所有游程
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
				runs[r].push_back(Run(runstarttemp, c, r));
				flag = 0;
				continue;
			}
			//【情况3】如果当前为0，结束一个run并保存
			if (flag == 1 && graynow == 0) {
				//保存游程
				runs[r].push_back(Run(runstarttemp, c - 1, r));
				flag = 0;
				continue;
			}

		}
	}

	/////////////【3.分析上下两行之间的游程相互关系并生成轮廓】
	std::vector<Run> runs_lastrow = {};
	std::vector<Run> runs_thisrow = {};
	std::vector<Run> runs_nextrow = runs[0];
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
	std::vector<ContourNewRuns>::iterator ActiveContours_temp, left, right;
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
			start_thisrunx = start_now;
			start_thisruny = rownum_now;
			end_thisrunx = end_now;
			end_thisruny = rownum_now;
			//
			start_now_sub1 = start_now - 1;
			end_now_add1 = end_now + 1;


			//【2-1】找出上一行游程中与当前游程有交集的部分
			index_intersectionwithlast.clear();
			//[实现1]
			int j = -1;
			for (Run& element : runs_lastrow) {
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
			for (Run& element : runs_nextrow) {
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

			//[3-2]无父子轮廓(当前游程与上一行无交集)
			if (index_intersectionwithlast.size() == 0) {
				//【!!!】无父子轮廓：当前行未在上一行中中找到与其连通的游程
					//【-------------------------------------------------创建外轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				 //[1]创建一对外轮廓
				ContourNewRuns contournew;
				//
				//
				contournew.ContourLeftheadx = end_thisrunx;
				contournew.ContourLeftheady = end_thisruny;
				contournew.ContourLefttailx = start_thisrunx;
				contournew.ContourLefttaily = start_thisruny;
				//
				contournew.ContourLeftSubPixel.Size = 0;
				contournew.ContourLeftSubPixel.insertBack__(end_thisrunx + 1, end_thisruny);
				contournew.ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
				//
				contournew.ContourLeftbounding.Size = 0;
				//for (int temp = end_thisrunx; temp >= start_thisrunx;temp--) {
				//	contournew.ContourLeftbounding.insertBack__(temp, end_thisruny);
				//}
				contournew.ContourLeftbounding.insertBack__(end_thisrunx, end_thisruny);
				contournew.ContourLeftbounding.insertBack__(start_thisrunx, end_thisruny);
				//
				contournew.IfActive = 1;
				contournew.type = 1;
				//
				//contournew.IndexBrother.Size = 0;
				//contournew.IndexSon.Size = 0;
				//
				activecontournow.push_back(ActiveContours.size());
				ContourFeatures.emplace_back(start_thisrunx, start_thisruny, end_thisrunx, end_thisruny, ActiveContours.size());
				//
				ActiveContours.push_back(contournew);
			}



			//[3-1]分叉联通
			if (index_intersectionwithnext.size() > 1) {
				//【!!!】分叉联通：父游程在子游程行中找到多个与其联通的游程
				//【-------------------------------------------------创建内轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				for (int j = 0; j < index_intersectionwithnext.size() - 1; j++) {
					ContourNewRuns contournew;
					//
					Run& rj = runs_nextrow[index_intersectionwithnext[j]];
					Run& rj1 = runs_nextrow[index_intersectionwithnext[j + 1]];
					//
					//
					contournew.ContourLeftheadx = rj.end;
					contournew.ContourLeftheady = rj.rownum;
					contournew.ContourLefttailx = rj1.start;
					contournew.ContourLefttaily = rj1.rownum;
					//
					contournew.ContourLeftSubPixel.Size = 0;
					contournew.ContourLeftSubPixel.insertBack__(rj.end + 1, rj.rownum + 1);
					contournew.ContourLeftSubPixel.insertBack(rj.end + 1, rownum_now + 1);
					contournew.ContourLeftSubPixel.insertBack(rj1.start, rownum_now + 1);
					contournew.ContourLeftSubPixel.insertBack(rj1.start, rownum_now + 2);
					//
					contournew.ContourLeftbounding.Size = 0;
					//for (int temp = rj.end; temp <= rj1.start; temp++) {
					//	contournew.ContourLeftbounding.insertBack__(temp, end_thisruny);
					//}
					contournew.ContourLeftbounding.insertBack__(rj.end, rj1.rownum);
					contournew.ContourLeftbounding.insertBack__(rj1.start, rj1.rownum);
					//
					//contournew.IndexBrother.Size = 0;
					//contournew.IndexSon.Size = 0;
					//
					contournew.IfActive = 1;
					contournew.type = 0;               //定义为内轮廓
					//
					activecontournow.push_back(ActiveContours.size());
					ContourFeatures.emplace_back(contournew.ContourLefttailx, contournew.ContourLefttaily, contournew.ContourLeftheadx, contournew.ContourLeftheady, ActiveContours.size());
					//
					ActiveContours.push_back(contournew);
				}
			}







			//[3-3]初始连通（当前游程第一个交集的上一行游程，也与本游程第一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast[0];
				if (index_intersectionwithnext___last[valuetemp2 * 2] == i) {
					int valuetemp_1 = find_contour_left_index(ContourFeatures, runs_lastrow[valuetemp2].start, runs_lastrow[valuetemp2].rownum, start_thisrunx, start_thisruny);
					//
					firstfather___start = runs_lastrow[valuetemp2].start;
					//
					ActiveContours[valuetemp_1].ContourLefttailx = start_thisrunx;
					ActiveContours[valuetemp_1].ContourLefttaily = start_thisruny;
					//
					if (firstfather___start - start_now >= 1) {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(firstfather___start, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
						//
						//for (int temp = firstfather___start+1; temp >= start_thisrunx; temp--) {
						//	ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(temp, rownum_now);
						//}

						if (firstfather___start - start_now > 1) {
							ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(firstfather___start - 1, rownum_now);
							ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(firstfather___start - 1, rownum_now);
						}
						ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx, rownum_now);
					}
					else if (firstfather___start - start_now <= -1) {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(firstfather___start, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
						//
						//for (int temp = firstfather___start+1; temp < start_thisrunx; temp++) {
						//	ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(temp, rownum_now-1);
						//}
						//ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx, start_thisruny);

						if (firstfather___start - start_now < -1) {
							ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx - 1, rownum_now - 1);
							ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx - 1, rownum_now - 1);
						}
						ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx, start_thisruny);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny);
						//
						ActiveContours[valuetemp_1].ContourLeftbounding.insertBack(start_thisrunx, start_thisruny);
					}
					//
					activecontournow.push_back(valuetemp_1);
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
					//[1]
					Run& ra = runs_lastrow[index_intersectionwithlast[a]];
					Run& ra1 = runs_lastrow[index_intersectionwithlast[a + 1]];


					//[2]找到当前交汇连通对应的左轮廓和右轮廓
					index_contour_left = find_contour_left_index(ContourFeatures, ra1.start, ra1.rownum);
					//
					ActiveContours[index_contour_left].ContourLefttailx = ra1.start - 1;
					ActiveContours[index_contour_left].ContourLefttaily = rownum_now;
					ActiveContours[index_contour_left].ContourLeftSubPixel.insertBack(ra1.start, rownum_now);
					//
					index_contour_right = find_contour_right_index(ContourFeatures, ra.end, ra.rownum);
					//
					ActiveContours[index_contour_left].ContourLeftheadx = ra.end + 1;
					ActiveContours[index_contour_left].ContourLeftheady = rownum_now;
					//
					ActiveContours[index_contour_right].ContourLeftSubPixel.insertFront(ra.end + 1, rownum_now);
					//

					//for (int temp = ra1.start-1; temp >= ra.end+1;temp--) {
					//	ActiveContours[index_contour_left].ContourLeftbounding.insertBack(temp, rownum_now);
					//}

					ActiveContours[index_contour_left].ContourLeftbounding.insertBack(ra1.start - 1, rownum_now);
					ActiveContours[index_contour_left].ContourLeftbounding.insertBack(ra1.start - 1, rownum_now);
					ActiveContours[index_contour_right].ContourLeftbounding.insertFront(ra.end + 1, rownum_now);
					ActiveContours[index_contour_right].ContourLeftbounding.insertFront(ra.end + 1, rownum_now);


					//[3]分析指向关系
					if (index_contour_left == index_contour_right) {
						//互相指向
						//【------------------------------------------------内轮廓完结------------------------------------------------】
						left = ActiveContours.begin() + index_contour_left;
						left->IfActive = 0;
						left->type = 0;
						//
						//
						DoneCount++;
						//
						find_int_erase(ContourFeatures, index_contour_left);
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


						//【新增判断已完结轮廓个数】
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
						left->ContourLefttailx = right->ContourLefttailx;
						left->ContourLefttaily = right->ContourLefttaily;
						right->ContourLeftheadx = -1;
						right->ContourLeftheady = -1;
						//
						left->ContourLeftSubPixel.insertBack(right->ContourLeftSubPixel);
						//
						left->ContourLeftbounding.insertBack(right->ContourLeftbounding);
						//
						right->ContourLeftSubPixel.head = nullptr;
						right->ContourLeftbounding.head = nullptr;
						//[2]处理轮廓包含关系
						l_type = left->type;
						r_type = right->type;
						if (l_type == r_type) {
							//[1]两不同的外子轮廓联结，右轮廓的儿子和兄弟分别成为左轮廓的儿子和兄弟

							left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
							//
						}
						else if (r_type == 1) {
							//[2]右轮廓的儿子成为左轮廓的兄弟，右轮廓的兄弟成为左轮廓的儿子
							left->IndexSon.insert(left->IndexSon.end(), right->IndexBrother.begin(), right->IndexBrother.end());
							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexSon.begin(), right->IndexSon.end());
							//
						}
						else {
							//[3]右轮廓的儿子和兄弟分别成为左轮廓的儿子和兄弟，左轮廓的type值变为00
							left->IndexBrother.insert(left->IndexBrother.end(), left->IndexSon.begin(), left->IndexSon.end());
							left->IndexSon.clear();
							//
							left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
							left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
							//
							left->type = 0;
						}
						//[3]
						right->IfActive = -1;
						//
						find_int2_erase(ContourFeatures, index_contour_left, left->ContourLefttailx, left->ContourLefttaily, index_contour_right);
					}

				}
			}



			//【新增判断已完结轮廓个数】
			if (DoneCount >= numthresh) {
				break;
			}

			//timeins2 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
			//start = static_cast<double>(getTickCount());



			//[3-5]终止连通（当前游程最后一个交集的上一行游程，也与本游程最后一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast.back();
				if (index_intersectionwithnext___last[valuetemp2 * 2 + 1] == i) {
					int valuetemp_1 = find_contour_right_index(ContourFeatures, runs_lastrow[valuetemp2].end, runs_lastrow[valuetemp2].rownum, end_thisrunx, end_thisruny);
					//
					lastfather_end = runs_lastrow[valuetemp2].end;   //当前游程的最后一个父游程
					//
					ActiveContours[valuetemp_1].ContourLeftheadx = end_thisrunx;
					ActiveContours[valuetemp_1].ContourLeftheady = end_thisruny;
					//
					//
					if (lastfather_end - end_now >= 1) {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(lastfather_end + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);
						//
						//for (int temp = lastfather_end-1; temp > end_thisrunx; temp--) {
						//	ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(temp, rownum_now - 1);
						//}
						//ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx, end_thisruny);

						if (lastfather_end - end_now > 1) {
							ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx + 1, rownum_now - 1);
							ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx + 1, rownum_now - 1);
						}
						ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx, end_thisruny);
					}
					else if (lastfather_end - end_now <= -1) {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(lastfather_end + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);
						//
						//for (int temp = lastfather_end+1; temp <= end_thisrunx; temp++) {
						//	ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(temp, rownum_now);
						//}
						if (lastfather_end - end_now < -1) {
							ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(lastfather_end + 1, rownum_now);
							ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(lastfather_end + 1, rownum_now);
						}
						ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx, rownum_now);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny);
						//
						ActiveContours[valuetemp_1].ContourLeftbounding.insertFront(end_thisrunx, end_thisruny);
					}
					//
					activecontournow.push_back(valuetemp_1);
				}

			}



			//timeins3 += ((double)getTickCount() - start) / getTickFrequency() * 1000;
			//start = static_cast<double>(getTickCount());




			//[3-6]无子父轮廓（当前游程与下一行游程无交集）
			if (index_intersectionwithnext.size() == 0) {
				/*【子轮廓联结】*/
				 //[2]找到p_left和p_right对应的轮廓索引
				index_contour_left = find_contour_left_index(ContourFeatures, start_thisrunx, start_thisruny);
				ActiveContours[index_contour_left].ContourLeftSubPixel.insertBack(start_thisrunx, start_thisruny + 1);
				//
				index_contour_right = find_contour_right_index(ContourFeatures, end_thisrunx, end_thisruny);
				ActiveContours[index_contour_right].ContourLeftSubPixel.insertFront(end_thisrunx + 1, end_thisruny + 1);


				//for (int temp = start_thisrunx; temp <= end_thisrunx; temp++) {
				//	ActiveContours[index_contour_left].ContourLeftbounding.insertBack(temp, start_thisruny);
				//}

				//ActiveContours[index_contour_left].ContourLeftbounding.insertBack(start_thisrunx, start_thisruny);
				//ActiveContours[index_contour_right].ContourLeftbounding.insertFront(end_thisrunx, end_thisruny);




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
					find_int_erase(ContourFeatures, index_contour_left);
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
							//
							int test = activecontournow.back();
							//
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



					//【新增判断已完结轮廓个数】
					if (DoneCount >= numthresh) {
						break;
					}
				}
				else {
					//【-------------------------------------------------轮廓连接合并------------------------------------------------】
					//不互相指向(将左轮廓并入右轮廓)
					//不互相指向(将右轮廓并入左轮廓)
					left = ActiveContours.begin() + index_contour_left;
					right = ActiveContours.begin() + index_contour_right;
					//[1]处理轮廓
					left->ContourLefttailx = right->ContourLefttailx;
					left->ContourLefttaily = right->ContourLefttaily;
					right->ContourLeftheadx = -1;
					right->ContourLeftheady = -1;
					//
					left->ContourLeftSubPixel.insertBack(right->ContourLeftSubPixel);
					//
					left->ContourLeftbounding.insertBack(right->ContourLeftbounding);
					//
					right->ContourLeftSubPixel.head = nullptr;
					right->ContourLeftbounding.head = nullptr;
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
						left->IndexBrother.insert(left->IndexBrother.end(), left->IndexSon.begin(), left->IndexSon.end());
						left->IndexSon.clear();
						//
						left->IndexSon.insert(left->IndexSon.end(), right->IndexSon.begin(), right->IndexSon.end());
						left->IndexBrother.insert(left->IndexBrother.end(), right->IndexBrother.begin(), right->IndexBrother.end());
						//
						left->type = 1;
					}
					//[3]
					right->IfActive = -1;
					//right->clear();
					//更新轮廓端点列表index_contour_right
					find_int2_erase(ContourFeatures, index_contour_left, left->ContourLefttailx, left->ContourLefttaily, index_contour_right);
				}
			}



			//【新增判断已完结轮廓个数】
			if (DoneCount >= numthresh) {
				break;
			}
		}
	}

	cv::Point offset = cv::Point(offset_x, offset_y);

	/////////////【4.整理最终的轮廓结果】
	contours = vector<vector<cv::Point>>(DoneCount);
	ConnectLabel = vector<int>(DoneCount);
	SonIndex = vector<vector<int>>(DoneCount);
	FatherIndex = vector<int>(DoneCount, -1);
	contours_bounding = vector<vector<cv::Point>>(DoneCount);
	areas.resize(DoneCount);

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
	for (ContourNewRuns&element : ActiveContours) {
		valuetemp++;
		//[2-1]
		if (element.IfActive == -1) {
			element.ContourLeftSubPixel.releaseContoursLinkedList();
			element.ContourLeftbounding.releaseContoursLinkedList();
			continue;
		}
		//[2-2]
		//实现1
		b = element.ContourLeftSubPixel.Size;
		contours[indextemp].resize(b);
		j = 0;
		while (element.ContourLeftSubPixel.head) {
			contours[indextemp][j].x = element.ContourLeftSubPixel.head->datax + offset_x;
			contours[indextemp][j].y = element.ContourLeftSubPixel.head->datay + offset_y;
			//
			Nodecontour_int* temp = element.ContourLeftSubPixel.head;
			element.ContourLeftSubPixel.head = temp->next;
			element.ContourLeftSubPixel.Size--;
			if (temp->prev) {
				temp->prev = nullptr;
			}
			delete temp;
			temp = nullptr;
			j++;
		}
		//
		areas[indextemp] = cv::contourArea(contours[indextemp]);
		//实现1
		b = element.ContourLeftbounding.Size;
		contours_bounding[indextemp].resize(b);
		j = 0;
		while (element.ContourLeftbounding.head) {
			contours_bounding[indextemp][j].x = element.ContourLeftbounding.head->datax + offset_x;
			contours_bounding[indextemp][j].y = element.ContourLeftbounding.head->datay + offset_y;
			//
			Nodecontour_int* temp = element.ContourLeftbounding.head;
			element.ContourLeftbounding.head = temp->next;
			element.ContourLeftbounding.Size--;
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
		//[4]其他中间结果赋值
		for (int&element1 : element.IndexSon) {
			FatherIndex[LabelMap_ori_to_now[element1]] = indextemp;
			SonIndex[indextemp].push_back(LabelMap_ori_to_now[element1]);
		}
		indextemp++;
	}


	return;
}
