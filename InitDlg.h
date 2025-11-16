#pragma once

#include <QWidget>

namespace Ui {
class InitDlg;
}

class InitDlg : public QWidget
{
    Q_OBJECT

public:
    using sPtr = std::shared_ptr<InitDlg>;
    using uPtr = std::unique_ptr<InitDlg>;

public:
    explicit InitDlg(QWidget *parent = nullptr);
    ~InitDlg();

signals:
    void sig_LoadData(int p_wUnitNum, int p_hUnitNum, int p_UnitSize, int p_BorderMode);

private slots:
    void on_pBtn_GenWorld_clicked();

private:
    Ui::InitDlg *ui;
};
