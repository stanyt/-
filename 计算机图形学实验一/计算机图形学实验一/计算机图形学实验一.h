
// 计算机图形学实验一.h: 计算机图形学实验一 应用程序的主头文件
//
#pragma once

#ifndef __AFXWIN_H__
	#error "在包含此文件之前包含 'pch.h' 以生成 PCH"
#endif

#include "resource.h"       // 主符号


// C计算机图形学实验一App:
// 有关此类的实现，请参阅 计算机图形学实验一.cpp
//

class C计算机图形学实验一App : public CWinApp
{
public:
	C计算机图形学实验一App() noexcept;


// 重写
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// 实现
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern C计算机图形学实验一App theApp;
