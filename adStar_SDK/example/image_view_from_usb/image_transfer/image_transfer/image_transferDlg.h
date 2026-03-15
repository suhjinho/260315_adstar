
// image_transferDlg.h : 헤더 파일
//

#pragma once
#include "afxbutton.h"
#include "afxeditbrowsectrl.h"
#include "AdcBulkUsb.h"
#include "afxwin.h"

#define CMD_GET_INFO 1 //need info
#define CMD_SET_POS 2 //need ack
#define CMD_SET_DATA 3
#define CMD_CLEAR 4

struct targetinfo
{
	targetinfo()
	{
		w=0;
		h=0;
		bpp=0;
	}
	int w;
	int h;
	int bpp;
	
};

// Cimage_transferDlg 대화 상자
class Cimage_transferDlg : public CDialogEx
{
// 생성입니다.
public:
	Cimage_transferDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_IMAGE_TRANSFER_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	CMFCButton m_btnConnect;
	CMFCButton m_btnTransfer;
	CMFCEditBrowseCtrl m_editFile;
	CAdcBulkUsb m_usb;
	BOOL m_bConnected;
	BOOL m_bDeviceDetected;
	void download();
	afx_msg void OnBnClickedMfcbuttonConnect();
	afx_msg void OnBnClickedMfcbuttonTransfer();
	afx_msg BOOL OnDeviceChange(UINT nEventType, DWORD_PTR dwData);
	CStatic m_staticDevice;
	targetinfo m_targetinfo;
	BOOL GetTargetInfo();
	afx_msg void OnBnClickedButton1();
	CButton m_btnClear;
};
