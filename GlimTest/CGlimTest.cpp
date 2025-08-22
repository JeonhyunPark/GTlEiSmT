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

    return FALSE;
}
