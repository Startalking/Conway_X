#pragma once

#include <QObject>
#include <QVector>
#include <QImage>
#include <QRandomGenerator>

#include <memory>
#include <tuple>

class LifeData : public QObject
{
    Q_OBJECT

public:
    using sPtr = std::shared_ptr<LifeData>;
    using uPtr = std::unique_ptr<LifeData>;

    using UnitState  = enum {ALIVE = 1, DEAD  = 0};
    using BorderMode = enum {CYCLE = 0, SELF_RE, BORDER_RE, ALIVE_ALL, DEAD_ALL, RANDOM};

    using UnitValue = quint8;
    using UnitSet = QVector<quint8>;
    using PosiSet = QVector<QPoint>;

public:
    explicit LifeData(int p_wUnitNum, int p_hUnitNum, int p_UnitSize, QObject *parent = nullptr);

    const PosiSet& GetAlivSet()const;
    UnitSet& GetUnitSet();
    void SetBorderMode(int p_Mode);

    inline auto GetUnitPara(){return std::tuple{m_xUnitNum,m_yUnitNum,m_UnitSize};};

private:
    inline int Cov2x(int p_i);
    inline int Cov2y(int p_i);
    inline int Cov2Nxt(int p_i);
    inline int Cov2i(int p_x, int p_y);

    inline UnitValue GetNeibValue(int p_i, int p_xBias, int p_yBias);
    inline UnitState GetNeibState(int p_i, int p_xBias, int p_yBias);

    inline int JudgeNeibAliveNum(int p_i);

signals:
    void sig_SetDataEnd();
    void sig_UpdateEnd();

public slots:
    void on_Update();

private:
    int m_xUnitNum = -1;
    int m_yUnitNum = -1;
    int m_UnitSize = -1;

    UnitSet m_UnitSet;
    PosiSet m_AlivSet;
    BorderMode m_BorderMode;

};
