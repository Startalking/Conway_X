#include "MainWorld.h"

MainWorld::MainWorld(LifeData::sPtr p_Data, int p_Border, QWidget *parent): QWidget(parent)
{
    m_Data = p_Data;
    m_Border = p_Border;

    auto [l_xUnitNum, l_yUnitNum, l_UnitSize] = m_Data->GetUnitPara();

    resize(l_xUnitNum * l_UnitSize + m_Border * 2, l_yUnitNum * l_UnitSize + m_Border * 2);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color:rgba(255,255,255,255)");
    setContextMenuPolicy(Qt::CustomContextMenu);

    m_RClickMenu = std::make_unique<QMenu>();
    m_ActReq_Run = std::make_unique<QAction>("运行");
    m_ActReq_Pause = std::make_unique<QAction>("暂停");
    m_ActReq_StepOne = std::make_unique<QAction>("步进");
    m_ActReq_Paint = std::make_unique<QAction>("绘制");
    m_ActReq_Clear = std::make_unique<QAction>("清除");
    m_ActReq_Reset = std::make_unique<QAction>("返回主菜单");
    m_ActReq_Quit = std::make_unique<QAction>("退出");

    connect(this, &MainWorld::customContextMenuRequested, this, &MainWorld::on_ShowMenu);

    connect(m_ActReq_Run.get(),&QAction::triggered, this, [this](){emit sig_Req_Run();});
    connect(m_ActReq_Pause.get(),&QAction::triggered, this, [this](){emit sig_Req_Pause();});
    connect(m_ActReq_StepOne.get(),&QAction::triggered, this, [this](){emit sig_Req_StepOne();});
    connect(m_ActReq_Paint.get(),&QAction::triggered, this, [this](){emit sig_Req_Paint();});
    connect(m_ActReq_Clear.get(),&QAction::triggered, this, [this](){emit sig_Req_Clear();});
    connect(m_ActReq_Reset.get(),&QAction::triggered, this, [this](){emit sig_Req_Reset();});
    connect(m_ActReq_Quit.get(),&QAction::triggered, this, [this](){emit sig_Req_Quit();});

    m_DataView = QImage(p_Data->GetUnitSet().data(), l_xUnitNum * l_UnitSize, l_yUnitNum * l_UnitSize, QImage::Format_Grayscale8);
}

void MainWorld::on_ShowMenu(const QPoint &p_Pos)
{
    m_RClickMenu->clear();

    switch (m_State)
    {
    case STATE::INIT:
    {
        m_RClickMenu->addAction(m_ActReq_Run.get());
        m_RClickMenu->addAction(m_ActReq_Clear.get());
        m_RClickMenu->addAction(m_ActReq_Reset.get());
        m_RClickMenu->addAction(m_ActReq_Quit.get());
        break;
    }
    case STATE::RUN:
    {
        m_RClickMenu->addAction(m_ActReq_Pause.get());
        m_RClickMenu->addAction(m_ActReq_Reset.get());
        m_RClickMenu->addAction(m_ActReq_Quit.get());
        break;
    }
    case STATE::PAUSE:
    {
        m_RClickMenu->addAction(m_ActReq_Run.get());
        m_RClickMenu->addAction(m_ActReq_StepOne.get());
        m_RClickMenu->addAction(m_ActReq_Paint.get());
        m_RClickMenu->addAction(m_ActReq_Reset.get());
        m_RClickMenu->addAction(m_ActReq_Quit.get());
        break;
    }
    default:
        break;
    }

    m_RClickMenu->popup(QCursor::pos());
}

void MainWorld::on_UpdateUnits()
{
    QPainter l_Painter(&m_DataView);

    //绘制存活单元
    l_Painter.setBrush(QBrush(Qt::black));

    int l_UnitSize = std::get<2>(m_Data->GetUnitPara());

    std::for_each(m_Data->GetAlivSet().begin(), m_Data->GetAlivSet().end(),
                  [&](auto& l_Pos)
                  {
                      l_Painter.drawRect(l_Pos.x(), l_Pos.y(), l_UnitSize - 1, l_UnitSize - 1);
                  });

    update();
}

MainWorld::~MainWorld() {}

void MainWorld::SetState(const STATE &p_State)
{
    m_State = p_State;
}

void MainWorld::mousePressEvent(QMouseEvent *p_Event)
{
    if(p_Event->button() == Qt::LeftButton && m_State == STATE::INIT)
    {
        int l_UnitSize = std::get<2>(m_Data->GetUnitPara());

        int l_LTPointX = (p_Event->pos().x() - m_Border) - (p_Event->pos().x() - m_Border)%l_UnitSize;
        int l_LTPointY = (p_Event->pos().y() - m_Border) - (p_Event->pos().y() - m_Border)%l_UnitSize;

        QPainter l_Painter(&m_DataView);

        //实现再次点击取消效果
        if((m_DataView.pixel(l_LTPointX, l_LTPointY) & 0x00ffffff) == 0x00ffffff)
        {
            l_Painter.setBrush(QBrush(Qt::black));
            l_Painter.setPen(QPen(Qt::black,1));
        }
        else
        {
            l_Painter.setBrush(QBrush(Qt::white));
            l_Painter.setPen(QPen(Qt::white,1));
        }

        l_Painter.drawRect(l_LTPointX, l_LTPointY, l_UnitSize - 1, l_UnitSize - 1);

        update();
    }

    QWidget::mousePressEvent(p_Event);
}

void MainWorld::paintEvent(QPaintEvent *p_Evet)
{
    QPainter l_Painter(this);

    m_DataViewPix = QPixmap::fromImage(m_DataView);

    if(!m_DataView.isNull())
    {
        l_Painter.drawPixmap(m_Border, m_Border, m_DataViewPix);
    }

    //叠加网格
    if(m_State == STATE::INIT)
    {
        AddGrid();
    }

    //绘制世界边界
    QPainter l_Painter_Border(this);
    l_Painter_Border.setPen(QPen(QColor(50,50,50),m_Border));
    l_Painter_Border.drawRect(0, 0, this->width(), this->height());

    QWidget::paintEvent(p_Evet);
}

void MainWorld::AddGrid()
{
    auto [l_xUnitNum, l_yUnitNum, l_UnitSize] = m_Data->GetUnitPara();

    QPainter l_Painter(this);

    l_Painter.setPen(QPen(Qt::black,1));

    for(int l_x = m_Border + 0; l_x <= l_xUnitNum * l_UnitSize + m_Border; l_x += l_UnitSize)
    {
        l_Painter.drawLine(l_x, m_Border, l_x, l_yUnitNum * l_UnitSize + m_Border);
    }

    for(int l_y = m_Border + 0; l_y <= l_yUnitNum * l_UnitSize + m_Border; l_y += l_UnitSize)
    {
        l_Painter.drawLine(m_Border, l_y, l_xUnitNum * l_UnitSize + m_Border, l_y);
    }
}

