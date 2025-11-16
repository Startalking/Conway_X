#include "MainCtrl.h"

MainCtrl::MainCtrl(QObject *parent)
    : QObject{parent}
{
    m_InitDlg = std::make_unique<InitDlg>();

    connect(m_InitDlg.get(), &InitDlg::sig_LoadData, this, &MainCtrl::on_LoadData);
}

void MainCtrl::on_LoadData(int p_xUnitNum, int p_yUnitNum, int p_UnitSize, int p_BorderMode)
{
    if(p_xUnitNum <= 0 || p_yUnitNum <= 0)
    {
        QMessageBox::question(nullptr,"提示","单元格数目应大于0！");
        return;
    }

    if(p_UnitSize <= 0)
    {
        QMessageBox::question(nullptr,"提示","单元尺寸应大于0！");
        return;
    }

    //4字节对齐问题
    int l_Tail_pix = p_xUnitNum * p_UnitSize % 4;

    if(l_Tail_pix != 0)
    {
        p_xUnitNum += ((p_UnitSize % l_Tail_pix) == 0? 1 : (p_UnitSize % l_Tail_pix));
    }

    //创建新数据与新世界
    m_Wolrd.release();
    m_Data.reset();

    m_Data = std::make_shared<LifeData>(p_xUnitNum, p_yUnitNum, p_UnitSize);
    m_Wolrd = std::make_unique<MainWorld>(m_Data);

    connect(m_Data.get(), &LifeData::sig_UpdateEnd, m_Wolrd.get(), &MainWorld::on_UpdateUnits);
    connect(&m_Timer_DataUpdate, &QTimer::timeout, m_Data.get(), &LifeData::on_Update);

    connect(m_Wolrd.get(), &MainWorld::sig_Req_Run, this, &MainCtrl::on_ReqRun);
    connect(m_Wolrd.get(), &MainWorld::sig_Req_Pause, this, &MainCtrl::on_ReqPause);
    connect(m_Wolrd.get(), &MainWorld::sig_Req_StepOne, this, &MainCtrl::on_ReqStepOne);
    connect(m_Wolrd.get(), &MainWorld::sig_Req_Paint, this, &MainCtrl::on_ReqPaint);
    connect(m_Wolrd.get(), &MainWorld::sig_Req_Clear, this, &MainCtrl::on_ReqClear);
    connect(m_Wolrd.get(), &MainWorld::sig_Req_Reset, this, &MainCtrl::on_ReqReset);
    connect(m_Wolrd.get(), &MainWorld::sig_Req_Quit, this, &MainCtrl::on_ReqQuit);

    m_Wolrd->SetState(MainWorld::STATE::INIT);
    m_Data->SetBorderMode(p_BorderMode);

    m_InitDlg->hide();
    m_Wolrd->show();
}

void MainCtrl::on_ReqRun()
{
    m_Wolrd->SetState(MainWorld::STATE::RUN);

    m_Timer_DataUpdate.start(100);
}

void MainCtrl::on_ReqPause()
{
    m_Wolrd->SetState(MainWorld::STATE::PAUSE);
    m_Timer_DataUpdate.stop();
}

void MainCtrl::on_ReqStepOne()
{
    m_Data->on_Update();
}

void MainCtrl::on_ReqPaint()
{
    m_Wolrd->SetState(MainWorld::STATE::INIT);
    m_Wolrd->update();
}

void MainCtrl::on_ReqClear()
{
    m_Data->GetUnitSet().fill(0xff);

    m_Wolrd->update();
}

void MainCtrl::on_ReqQuit()
{
    m_Timer_DataUpdate.stop();

    m_Wolrd->close();
}

void MainCtrl::on_ReqReset()
{
    m_Timer_DataUpdate.stop();

    m_Wolrd->close();

    m_InitDlg->show();
}
