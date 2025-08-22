#pragma once
#include "resource.h"
#include <afxwin.h>
#include <vector>
#include <thread>
#include <atomic>

struct PointF
{
    double x;
    double y;
};

class CDrawCircle : public CDialogEx
{
    DECLARE_DYNAMIC(CDrawCircle)
public:
    CDrawCircle(CWnd* pParent = nullptr);
    virtual ~CDrawCircle();

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_DIALOG1 };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    afx_msg void OnPaint();
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void OnBnClickedButtonInit();
    afx_msg void OnBnClickedButtonRandomMove();
    DECLARE_MESSAGE_MAP()

private:
    CImage image;
    std::vector<PointF> m_clickPoints;
    int m_selectedIndex;
    bool m_dragging;
    double m_radius;
    int m_thickness;
    std::atomic<bool> m_running;
    std::atomic<bool> m_stopRequested;

    void SetPixelCImage(CImage* image, int x, int y, DWORD color);
    void DrawCircle(CImage* image, PointF p, int r, DWORD color);
    bool IsInCircle(int i, int j , PointF p, int radius);
    bool CalcCircumcircle(PointF p1, PointF p2, PointF p3, PointF& center, double& radius);
    void DrawCross(CImage* pImage, PointF p);
    void StartRandomMoveThread();
};