
// 000MFCDlg.h: 头文件
//

#pragma once
#include <vtkActor.h>
#include <vtkNamedColors.h>
#include <vtkNew.h>
#include <vtkObjectFactory.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkRenderer.h>
// headers needed for this example
#include <vtkActor2D.h>
#include <vtkDICOMImageReader.h>
#include <vtkImageViewer2.h>
#include <vtkInteractorStyleImage.h>
#include <vtkTextMapper.h>
#include <vtkTextProperty.h>
#include<vtkSmartPointer.h>
#include <vtkLookupTable.h> 
#include <vtkImageMapToColors.h>  
#include <vtkImageActor.h>
#include<vtkScalarBarWidget.h>
#include<vtkScalarBarActor.h>
#include <vtkAxesActor.h>
#include <vtkImageData.h>
#include <vtkImagePlaneWidget.h>
#include <vtkCellPicker.h>
#include <vtkProperty.h>
#include <vtkCamera.h>
#include <vtkActor.h>
#include <vtkNamedColors.h>
#include <vtkNew.h>
#include <vtkObjectFactory.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkRenderer.h>
// headers needed for this example
#include <vtkOrientationMarkerWidget.h>
#include <vtkDICOMImageReader.h>
#include <vtkImageReader2.h>
#include <vtkImageViewer2.h>
#include <vtkInteractorStyleImage.h>
#include <vtkTextMapper.h>
#include<vtkImageFlip.h>
#include<vtkImageMapper3D.h>
#include<vtkTextActor.h>
// needed to easily convert int to std::string
#include <sstream>
#include<vtkImageMapToWindowLevelColors.h>
#include <vtkImageReader2Factory.h>
#include "vtkAutoInit.h" 
VTK_MODULE_INIT(vtkRenderingOpenGL2);
VTK_MODULE_INIT(vtkInteractionStyle);
VTK_MODULE_INIT(vtkRenderingFreeType);
VTK_MODULE_INIT(vtkRenderingVolumeOpenGL2)
#include <vtkCommand.h>
#include <vtkFixedPointVolumeRayCastMapper.h>
#include <vtkVolumeProperty.h>
#include <vtkPiecewiseFunction.h>
#include <vtkColorTransferFunction.h>
#include <vtkGPUVolumeRayCastMapper.h>
#include <vtkSliderWidget.h>
#include <vtkSliderRepresentation2D.h>

// CMy000MFCDlg 对话框
class CMy000MFCDlg : public CDialogEx
{
// 构造
public:
	CMy000MFCDlg(CWnd* pParent = nullptr);	// 标准构造函数

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MY000MFC_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持


// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
	virtual void OnCancel();
public:
	afx_msg void OnBnClickedBtn1();
	CWnd* pWnd = GetDlgItem(IDC_PIC4);
	CString filePath;
	HWND hWnd = pWnd->GetSafeHwnd();
	afx_msg void OnBnClickedReadfile();
	afx_msg void OnBnClickedVolumerender();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);

	BOOL m_bRendering;

	void vtkInit();//初始化vtk的各种变量
	vtkSmartPointer<vtkVolumeProperty> SetVolumeProperty();//设置体渲染属性
	void SetupImagePlane(vtkImagePlaneWidget* plane, vtkAlgorithmOutput* input, vtkCellPicker* picker,
		int orientation, const int dimensions[3], double windowLevel[2], double opacity = 0.1);	//设置planeWidget的属性
	void SetWindowLevel(vtkSmartPointer<vtkImageMapToWindowLevelColors> windowlevel, vtkSmartPointer<vtkImagePlaneWidget> imageplane);



	vtkSmartPointer <vtkDICOMImageReader> reader1;
	vtkSmartPointer<vtkImageFlip> reader;
	vtkSmartPointer<vtkImagePlaneWidget> imagePlaneX;
	vtkSmartPointer<vtkImagePlaneWidget> imagePlaneY;
	vtkSmartPointer<vtkImagePlaneWidget> imagePlaneZ;
	vtkSmartPointer<vtkCellPicker> picker;
	vtkSmartPointer<vtkRenderer> renderer_3D;
	vtkSmartPointer<vtkRenderer> renderer_x;
	vtkSmartPointer<vtkRenderer> renderer_y;
	vtkSmartPointer<vtkRenderer> renderer_z;
	vtkSmartPointer<vtkRenderWindow> renderWindow_3D;
	vtkSmartPointer<vtkRenderWindow> renderWindow_x;
	vtkSmartPointer<vtkRenderWindow> renderWindow_y;
	vtkSmartPointer<vtkRenderWindow> renderWindow_z;
	vtkSmartPointer<vtkGPUVolumeRayCastMapper> volumeMapper;
	vtkSmartPointer<vtkVolume> volume;
	vtkSmartPointer<vtkVolumeProperty> volumeProperty;
	vtkSmartPointer<vtkPiecewiseFunction> compositeOpacity;
	vtkSmartPointer<vtkPiecewiseFunction> volumeGradientOpacity;
	vtkSmartPointer<vtkColorTransferFunction> color;
	vtkSmartPointer< vtkRenderWindowInteractor> renderWindowInteractor_3D;
	vtkSmartPointer< vtkRenderWindowInteractor> renderWindowInteractor_x;
	vtkSmartPointer< vtkRenderWindowInteractor> renderWindowInteractor_y;
	vtkSmartPointer< vtkRenderWindowInteractor> renderWindowInteractor_z;
	vtkSmartPointer<vtkInteractorStyleTrackballCamera> style_3D;
	vtkSmartPointer<vtkInteractorStyleTrackballCamera> style_x;
	vtkSmartPointer<vtkInteractorStyleTrackballCamera> style_y;
	vtkSmartPointer<vtkInteractorStyleTrackballCamera> style_z;
	vtkSmartPointer<vtkRenderer> renderer3D;
	vtkSmartPointer<vtkRenderer> rendererx;
	vtkSmartPointer<vtkRenderer> renderery;
	vtkSmartPointer<vtkRenderer> rendererz;
	vtkSmartPointer<vtkImageActor> ImageActorX;
	vtkSmartPointer<vtkImageActor> ImageActorY;
	vtkSmartPointer<vtkImageActor> ImageActorZ;
	vtkSmartPointer<vtkImageMapToWindowLevelColors> windowLevelx;
	vtkSmartPointer<vtkImageMapToWindowLevelColors> windowLevely;
	vtkSmartPointer<vtkImageMapToWindowLevelColors> windowLevelz;
	vtkSmartPointer <vtkOrientationMarkerWidget> orientationWidget;
	vtkSmartPointer <vtkAxesActor> iconActor;
	vtkSmartPointer<vtkSliderWidget> sliderX;
	vtkSmartPointer<vtkSliderRepresentation2D> sliderRepX;

	CWnd* pWnd_3D;
	CWnd* pWnd_x;
	CWnd* pWnd_y;
	CWnd* pWnd_z;
	HWND hWnd_3D;
	HWND hWnd_x;
	HWND hWnd_y;
	HWND hWnd_z;
	CRect rect_3D;
	CRect rect_x;
	CRect rect_y;
	CRect rect_z;
	int dimensions[3] = { 0,0,0 };
	double windowLevel[2] = { 800, 400 };
	
	afx_msg void OnBnClickedMrp();
	

};


