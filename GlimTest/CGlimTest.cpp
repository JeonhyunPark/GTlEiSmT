// CircleApp.cpp
#include "pch.h"
#include "CGlimTest.h"

CGlimTest theApp;

BOOL CGlimTest::InitInstance()
{
    CWinApp::InitInstance();

    CDrawCircle dlg;
    m_pMainWnd = &dlg;
    dlg.DoModal();

    return FALSE;  // 다이얼로그 기반 앱은 FALSE 리턴
}
