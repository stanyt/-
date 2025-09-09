
// 计算机图形学实验三View.h: C计算机图形学实验三View 类的接口
//

#pragma once
#include<initializer_list>
#include "InputW.h"
class C计算机图形学实验三View : public CView
{
protected: // 仅从序列化创建
	C计算机图形学实验三View() noexcept;
	DECLARE_DYNCREATE(C计算机图形学实验三View)

// 特性
public:

	C计算机图形学实验三Doc* GetDocument() const;
	//2D图形

	struct Matrix3f {//二维线性矩阵
		float arr[9];
		void operator<<(std::initializer_list<float> list) {//使用初始化列表设置矩阵值
			std::initializer_list<float>::iterator iter = list.begin();
			for (int i = 0; i < list.size(); ++i,++iter) {
				arr[i] = *iter;
			}
		}
	};
	struct Vector3f {
		float x, y, w;
		void operator<<(std::initializer_list<float> list) {//使用初始化列表设置向量值
			auto iter = list.begin();
			x = *iter;
			y = *(iter+1);
			w = *(iter+2);
		}
	};
	bool finish,followMouse,isAnim;
	CPoint MousePrevPoint;
	InputW* iw;

	//3D物体数据结构
	enum class Axis{X,Y,Z};
	struct Point {
		float x=0;
		float y=0;
		float z=0;
	};
	struct MyObject3D {
		Point* Vertexs;
		int Pnts;
		float mid_x=0;
		float mid_y=0;
		float mid_z=0;
	};
	MyObject3D myobj3D;
	struct Matrix4f {//三维线性矩阵
		float arr[16];
		void operator<<(std::initializer_list<float> list) {
			std::initializer_list<float>::iterator iter = list.begin();
			for (int i = 0; i < list.size(); ++i, ++iter) {
				arr[i] = *iter;
			}
		}

	};
	struct Vector4f {
		float x, y, z, w;
		void operator<<(std::initializer_list<float> list) {
			auto iter = list.begin();
			x = *iter;
			y = *(iter + 1);
			z = *(iter + 2);
			w = *(iter + 3);
		}
	};

// 操作
public:
	//画线算法
	void DDALine(CDC* pDC, int x0, int y0, int x1, int y1, COLORREF color);
	void BRHCircle(CDC* pDC, int x0, int y0, int r, COLORREF color);
	void drawObject(CDC* pDC, C计算机图形学实验三Doc::MyObject2D& obj);//为自定义的绘图函数 ，可以尝试调用 实验一的函数实现。

	Vector3f Cross(const Matrix3f& m, const Vector3f& v);
	Matrix3f Cross(const Matrix3f& l, const Matrix3f& r);

	Vector4f Cross(const Matrix4f& m, const Vector4f& v);
	Matrix4f Cross(const Matrix4f& l, const Matrix4f& r);


	//2D
	void myglTranslatef(float x, float y, C计算机图形学实验三Doc::MyObject2D& obj);//参数 表示 目标分别沿 x 、 y轴正向平移的偏移量 C Object 为自己定义的对象类 ，可以是多边形
	void myglRotatef(float angle, float x, float y, C计算机图形学实验三Doc::MyObject2D& obj);// 目标绕指定点(x,y), 逆时针旋转角度 angle
	void myglScalef(float x, float y, C计算机图形学实验三Doc::MyObject2D& obj);// 参数表示 目标分别沿 x 、 y 轴缩放的比例因子

	//3D
	void myglTranslatef3D(float x, float y,float z, MyObject3D& obj);//参数 表示 目标分别沿 x、y、z轴正向平移的偏移量 Object 为自己定义的对象类，可以是多边形
	void myglRotatef3D(float angle, Axis&axis/*旋转轴*/, MyObject3D& obj);// 目标绕指定轴X、Y、Z, 逆时针旋转角度angle
	void myglScalef3D(float x, float y,float z, MyObject3D& obj);// 参数表示目标分别沿 x、y、z 轴缩放的比例因子
// 重写
public:
	virtual void OnDraw(CDC* pDC);  // 重写以绘制该视图
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// 实现
public:
	virtual ~C计算机图形学实验三View();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 生成的消息映射函数
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnInputtransInput();
	afx_msg void OnInputtrans32772();
	afx_msg void OnInputtrans32773();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};

#ifndef _DEBUG  // 计算机图形学实验三View.cpp 中的调试版本
inline C计算机图形学实验三Doc* C计算机图形学实验三View::GetDocument() const
   { return reinterpret_cast<C计算机图形学实验三Doc*>(m_pDocument); }
#endif

