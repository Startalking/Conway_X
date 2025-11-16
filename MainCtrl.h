#pragma once

#include <QObject>
#include <QTimer>

#include "InitDlg.h"
#include "LifeData.h"
#include "MainWorld.h"

class MainCtrl : public QObject
{
    Q_OBJECT

public:
    using sPtr = std::shared_ptr<MainCtrl>;
    using uPtr = std::unique_ptr<MainCtrl>;

public:
    explicit MainCtrl(QObject *parent = nullptr);

    void ShowInitMenu(){m_InitDlg->show();};


public slots:
    void on_LoadData(int p_xUnitNum, int p_yUnitNum, int p_UnitSize, int p_BorderMode);
    void on_ReqRun();
    void on_ReqPause();
    void on_ReqStepOne();
    void on_ReqPaint();
    void on_ReqClear();
    void on_ReqQuit();
    void on_ReqReset();

signals:


private:
    LifeData::sPtr m_Data;
    InitDlg::uPtr m_InitDlg;
    MainWorld::uPtr m_Wolrd;

    QTimer m_Timer_DataUpdate;
};
