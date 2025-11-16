#include "InitDlg.h"
#include "ui_InitDlg.h"

InitDlg::InitDlg(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::InitDlg)
{
    ui->setupUi(this);

    setWindowFlags(windowFlags() & ~(Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint));

    ui->cBox_BorderMode->addItem("周而复始");
    ui->cBox_BorderMode->addItem("镜中之人");
    ui->cBox_BorderMode->addItem("跨界魅影");
    ui->cBox_BorderMode->addItem("永生甘泉");
    ui->cBox_BorderMode->addItem("亡者栖语");
    ui->cBox_BorderMode->addItem("暗潮涨落");

    ui->cBox_BorderMode->setCurrentIndex(4);
}

InitDlg::~InitDlg()
{
    delete ui;
}

void InitDlg::on_pBtn_GenWorld_clicked()
{
    int l_wUnitNum = ui->Edit_wUnitNum->text().toInt();
    int l_hUnitNum = ui->Edit_hUnitNum->text().toInt();
    int l_UnitSize = ui->Edit_UnitSize->text().toInt();
    int l_BorderMode = ui->cBox_BorderMode->currentIndex();

    emit sig_LoadData(l_wUnitNum, l_hUnitNum, l_UnitSize, l_BorderMode);
}

