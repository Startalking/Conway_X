#pragma once


#include <QWidget>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QMenu>
#include <QAction>

#include "LifeData.h"

class MainWorld : public QWidget
{
    Q_OBJECT

public:
    using sPtr = std::shared_ptr<MainWorld>;
    using uPtr = std::unique_ptr<MainWorld>;

    enum class STATE
    {
        UNDEF,INIT,PAUSE,RUN
    };

public:
    MainWorld(LifeData::sPtr p_Data, int p_Border = 5, QWidget *parent = nullptr);
    ~MainWorld();

    void SetState(const STATE& p_State);

protected:
    void mousePressEvent(QMouseEvent* p_Event)override;
    void paintEvent(QPaintEvent* p_Evet)override;
    void AddGrid();

signals:
    void sig_Req_Run();
    void sig_Req_Pause();
    void sig_Req_StepOne();
    void sig_Req_Reset();
    void sig_Req_Paint();
    void sig_Req_Clear();
    void sig_Req_Quit();

public slots:
    void on_ShowMenu(const QPoint& p_Pos);
    void on_UpdateUnits();


private:
    int m_Border = -1;

    LifeData::sPtr m_Data;
    QImage  m_DataView;
    QPixmap m_DataViewPix;

    STATE m_State;

    std::unique_ptr<QMenu> m_RClickMenu;
    std::unique_ptr<QAction> m_ActReq_Run;
    std::unique_ptr<QAction> m_ActReq_Pause;
    std::unique_ptr<QAction> m_ActReq_StepOne;
    std::unique_ptr<QAction> m_ActReq_Paint;
    std::unique_ptr<QAction> m_ActReq_Clear;
    std::unique_ptr<QAction> m_ActReq_Reset;
    std::unique_ptr<QAction> m_ActReq_Quit;
};
