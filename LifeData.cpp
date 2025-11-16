#include "LifeData.h"

LifeData::LifeData(int p_wUnitNum, int p_hUnitNum, int p_UnitSize, QObject *parent)
    : QObject{parent}
{
    m_xUnitNum = p_wUnitNum;
    m_yUnitNum = p_hUnitNum;
    m_UnitSize = p_UnitSize;

    m_AlivSet.reserve(p_wUnitNum * p_UnitSize * p_hUnitNum* p_UnitSize);

    m_UnitSet.fill(0xff, p_wUnitNum * p_UnitSize * p_hUnitNum* p_UnitSize);
}

const LifeData::PosiSet &LifeData::GetAlivSet() const
{
    return m_AlivSet;
}

LifeData::UnitSet &LifeData::GetUnitSet()
{
    return m_UnitSet;
}

void LifeData::SetBorderMode(int p_Mode)
{
    m_BorderMode = static_cast<BorderMode>(p_Mode);
}

int LifeData::Cov2y(int p_i)
{
    return p_i/(m_xUnitNum * m_UnitSize);
}

int LifeData::Cov2x(int p_i)
{
    return p_i % (m_xUnitNum * m_UnitSize);
}

int LifeData::Cov2Nxt(int p_i)
{
    return (Cov2x(p_i) + m_UnitSize < m_xUnitNum * m_UnitSize) ? p_i + m_UnitSize : p_i + (m_UnitSize - 1) * m_xUnitNum * m_UnitSize + m_UnitSize;
}

int LifeData::Cov2i(int p_x, int p_y)
{
    return p_y * (m_xUnitNum * m_UnitSize) + p_x;
}

LifeData::UnitValue LifeData::GetNeibValue(int p_i, int p_xBias, int p_yBias)
{
    int l_Self_x = Cov2x(p_i);
    int l_Self_y = Cov2y(p_i);

    int l_x = l_Self_x + p_xBias * m_UnitSize;
    int l_y = l_Self_y + p_yBias * m_UnitSize;

    //边界情形处理
    switch (m_BorderMode)
    {
    case BorderMode::CYCLE:
    {
        if(l_x < 0)                         {l_x = (m_xUnitNum -1) * m_UnitSize;}
        if(l_x >= m_xUnitNum * m_UnitSize)  {l_x = 0;}
        if(l_y < 0)                         {l_y = (m_yUnitNum - 1) * m_UnitSize;}
        if(l_y >= m_yUnitNum * m_UnitSize)  {l_y = 0;}

        break;
    }
    case BorderMode::SELF_RE:
    {
        if(l_x < 0 || l_y < 0 || l_x >= m_xUnitNum * m_UnitSize || l_y >= m_yUnitNum * m_UnitSize)
        {
            l_x = l_Self_x;
            l_y = l_Self_y;
        }

        break;
    }
    case BorderMode::BORDER_RE:
    {
        if(l_x < 0)                         {l_x = 0;}
        if(l_x >= m_xUnitNum * m_UnitSize)  {l_x = (m_xUnitNum -1) * m_UnitSize;}
        if(l_y < 0)                         {l_y = 0;}
        if(l_y >= m_yUnitNum * m_UnitSize)  {l_y = (m_yUnitNum - 1) * m_UnitSize;}

        break;
    }
    case BorderMode::ALIVE_ALL:
    {
        if(l_x < 0 || l_y < 0 || l_x >= m_xUnitNum * m_UnitSize || l_y >= m_yUnitNum * m_UnitSize)
        {
            return 0x00;
        }
    }
    case BorderMode::DEAD_ALL:
    {
        if(l_x < 0 || l_y < 0 || l_x >= m_xUnitNum * m_UnitSize || l_y >= m_yUnitNum * m_UnitSize)
        {
            return 0xff;
        }
    }
    case BorderMode::RANDOM:
    {
        if(l_x < 0 || l_y < 0 || l_x >= m_xUnitNum * m_UnitSize || l_y >= m_yUnitNum * m_UnitSize)
        {
            return QRandomGenerator::global()->bounded(1.00) > 0.5? 0xff: 0x00;
        }
    }
    default:
        break;
    }

    return m_UnitSet.at(Cov2i(l_x, l_y));
}

LifeData::UnitState LifeData::GetNeibState(int p_i, int p_xBias, int p_yBias)
{
    return GetNeibValue(p_i, p_xBias, p_yBias) > 128 ? UnitState::DEAD : UnitState::ALIVE;
}

int LifeData::JudgeNeibAliveNum(int p_i)
{
    return (int)GetNeibState(p_i, -1,-1) + (int)GetNeibState(p_i, 0,-1) + (int)GetNeibState(p_i, 1,-1) +
           (int)GetNeibState(p_i, -1,0) +  (int)GetNeibState(p_i, 1,0) +
           (int)GetNeibState(p_i, -1,1) + (int)GetNeibState(p_i, 0,1) + (int)GetNeibState(p_i, 1,1);
}

void LifeData::on_Update()
{
    int l_NeibAliveNum = 0;

    m_AlivSet.clear();

    for(int l_Index = 0; l_Index < m_UnitSet.size(); l_Index = Cov2Nxt(l_Index))
    {
        l_NeibAliveNum = JudgeNeibAliveNum(l_Index);

        //满足条件的存活者继续存活
        if(m_UnitSet.at(l_Index) < 128 && (l_NeibAliveNum == 2 || l_NeibAliveNum == 3))
        {
            m_AlivSet.push_back(QPoint(Cov2x(l_Index),Cov2y(l_Index)));
        }

        //满足条件的消亡者新生
        if(m_UnitSet.at(l_Index) > 128 && l_NeibAliveNum == 3)
        {
            m_AlivSet.push_back(QPoint(Cov2x(l_Index),Cov2y(l_Index)));
        }
    }

    m_UnitSet.fill(0xff);

    emit sig_UpdateEnd();
}
