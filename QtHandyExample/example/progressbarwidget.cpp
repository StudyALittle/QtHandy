#include "progressbarwidget.h"
#include <QVBoxLayout>
#include <QCheckBox>
#include <QIntValidator>
#include <QSpinBox>
#include <qhcombobox.h>
#include <qhwidgetzoom.h>
#include <qhlineedit.h>
#include "generalwidget.h"

ProgressBarWidget::ProgressBarWidget(QWidget *parent) : QScrollArea(parent)
{
    auto *contentWidget = new QWidget;
    this->setWidget(contentWidget);
    this->setWidgetResizable(true);

    auto *ly = new QVBoxLayout(contentWidget);
    ly->setSpacing(26);

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("线性进度条"), CODE_REFPOS);

        auto *cboxTextAligns = new QhComboBox;
        cboxTextAligns->addItems({tr("文本位置-跟随进度"), tr("文本位置-靠左"), tr("文本位置-靠右"),
            tr("文本位置-靠右[外部]"), tr("文本位置-居中")});

        auto *cboxOrient = new QhComboBox;
        cboxOrient->addItems({tr("渐变色方向-水平"), tr("渐变色方向-垂直")});

        auto *checkBoxGColor = new QCheckBox(tr("渐变色是否启用"));

        auto *lySet = new QHBoxLayout;
        auto *sboxValue = new QSpinBox;
        sboxValue->setRange(0, 100);
        sboxValue->setValue(50);
        sboxValue->setMaximumWidth(100);
        lySet->addWidget(new QhLabel(tr("进度值")));
        lySet->addWidget(sboxValue);
        lySet->addStretch(1);
        lySet->setSpacing(12);
        lySet->setContentsMargins(0, 0, 0, 0);

        auto *bar = new QhProgressBar;
        bar->setType(QhProgressBar::Line);
        bar->setTextVisible(true);
        bar->setStyleSheet(
            "QhProgressBar {"
            "color: #333333;"
            "qproperty-pBackground: #F0F0F0;"
            "qproperty-pChunkBackground: rgb(64, 158, 255); }");
        bar->setRange(0, 100);
        bar->setValue(sboxValue->value());

        connect(cboxTextAligns, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [bar](int index) { bar->setTextAlign(static_cast<QhProgressBar::TextAlign>(index)); });
        connect(cboxOrient, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [bar](int index) { bar->setGradientOrientation(static_cast<Qt::Orientation>(index + 1)); });
        connect(checkBoxGColor, &QCheckBox::clicked, this, [bar](bool b) {
            if (b)
                bar->setGradients({
                    {0.0, Qt::yellow},
                    {1.0, Qt::red},
                });
            else
                bar->setGradients({});
        });
        connect(sboxValue, QOverload<int>::of(&QSpinBox::valueChanged), this, [bar](int n) {
            bar->setValue(n);
            bar->setFixedText(QString("%1.custom").arg(n));
        });

        gly->addWidget(title, 0, 0, 1, 5);
        gly->addWidget(cboxTextAligns, 1, 0);
        gly->addWidget(cboxOrient, 1, 1);
        gly->addWidget(checkBoxGColor, 1, 2);
        gly->addLayout(lySet, 1, 3);
        gly->addWidget(bar, 2, 0, 1, 4);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 4);
        ly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("步骤度条"), CODE_REFPOS);

        auto *lySet = new QHBoxLayout;
        auto *sboxValue = new QSpinBox;
        sboxValue->setRange(0, 100);
        sboxValue->setValue(50);
        sboxValue->setMaximumWidth(100);
        lySet->addWidget(new QhLabel(tr("进度值")));
        lySet->addWidget(sboxValue);
        lySet->addStretch(1);
        lySet->setSpacing(12);
        lySet->setContentsMargins(0, 0, 0, 0);

        auto *bar = new QhProgressBar;
        bar->setFixedHeight(12);
        bar->setType(QhProgressBar::StepLine);
        bar->setTextAlign(QhProgressBar::AlignOutRight);
        bar->setTextVisible(true);
        bar->setStyleSheet(R"(
            QProgressBar {
                color: #333333;
                qproperty-pBackground: #F0F0F0;
                qproperty-pChunkBackground: #409EFF;
            }
        )");

        bar->setRange(0, 100);
        bar->setValue(sboxValue->value());

        connect(sboxValue, QOverload<int>::of(&QSpinBox::valueChanged), this, [bar](int n) { bar->setValue(n); });

        gly->addWidget(title, 0, 0, 1, 3);
        gly->addLayout(lySet, 1, 0);
        gly->addWidget(bar, 2, 0, 1, 2);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 2);
        ly->addLayout(gly);
    }

    auto *hly = new QHBoxLayout;
    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("圆形进度条"), CODE_REFPOS);

        auto *checkBoxGColor = new QCheckBox(tr("渐变色是否启用"));

        auto *sboxWidth = new QDoubleSpinBox;
        sboxWidth->setRange(0, 1.0);
        sboxWidth->setValue(0.2);
        sboxWidth->setSingleStep(0.06);
        sboxWidth->setMaximumWidth(100);
        auto *lySet = new QHBoxLayout;
        auto *sboxValue = new QSpinBox;
        sboxValue->setRange(0, 100);
        sboxValue->setValue(50);
        sboxValue->setMaximumWidth(100);
        lySet->addWidget(new QhLabel(tr("圆环宽度比例")));
        lySet->addWidget(sboxWidth);
        lySet->addWidget(new QhLabel(tr("进度值")));
        lySet->addWidget(sboxValue);
        lySet->addStretch(1);
        lySet->setSpacing(12);
        lySet->setContentsMargins(0, 0, 0, 0);

        auto *bar = new QhProgressBar;
        bar->setType(QhProgressBar::Circle);
        bar->setSecondaryText("CPU使用率");
        {
            QPen pen;
            pen.setColor(Qt::gray);
            QFont font;
            font.setPixelSize(26);
            bar->setSecondaryTextPen(pen);
            bar->setSecondaryTextFont(font);
        }

        bar->setFixedSize(200, 200);
        bar->setCircleWidthRatio(sboxWidth->value());
        bar->setBackground(QColor(0xF0, 0xF0, 0xF0));
        bar->setChunkBackground(QColor(82, 196, 26));
        bar->setStyleSheet(
            "QhProgressBar {"
            "color: black;"
            "font-size: 20px; font-weight: 600;"
            "}");
        bar->setGradients({
            {0.0, Qt::yellow},
            {0.9, Qt::red},
            {1.0, Qt::yellow},
        });
        bar->setValue(sboxValue->value());

        // bar->setFixedText(tr("66.66%"));

        connect(sboxWidth, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this,
            [bar](double d) { bar->setCircleWidthRatio(d); });
        connect(sboxValue, QOverload<int>::of(&QSpinBox::valueChanged), this, [bar](int d) {
            bar->setValue(d);
            bar->setFixedText(QString("%1.custom").arg(d));
        });

        checkBoxGColor->setChecked(true);
        connect(checkBoxGColor, &QCheckBox::clicked, this, [bar](bool b) {
            if (b)
                bar->setGradients({
                    {0.0, Qt::yellow},
                    {0.9, Qt::red},
                    {1.0, Qt::yellow},
                });
            else
                bar->setGradients({});
        });

        gly->addWidget(title, 0, 0, 1, 4);
        gly->addWidget(checkBoxGColor, 1, 0);
        gly->addLayout(lySet, 1, 1);
        gly->addWidget(bar, 2, 0, 1, 2);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 3);
        hly->addLayout(gly);
    }

    {
        auto *gly = new QGridLayout;
        gly->setVerticalSpacing(12);
        auto *title = GeneralWidget::createGroupTitle(tr("仪表盘进度条"), CODE_REFPOS);

        auto *checkBoxGColor = new QCheckBox(tr("渐变色是否启用"));

        auto *sboxWidth = new QDoubleSpinBox;
        sboxWidth->setRange(0, 1.0);
        sboxWidth->setValue(0.2);
        sboxWidth->setSingleStep(0.06);
        sboxWidth->setMaximumWidth(100);
        auto *lySet = new QHBoxLayout;
        auto *sboxValue = new QSpinBox;
        sboxValue->setRange(0, 100);
        sboxValue->setValue(50);
        sboxValue->setMaximumWidth(100);
        lySet->addWidget(new QhLabel(tr("圆环宽度比例")));
        lySet->addWidget(sboxWidth);
        lySet->addWidget(new QhLabel(tr("进度值")));
        lySet->addWidget(sboxValue);
        lySet->addStretch(1);
        lySet->setSpacing(12);
        lySet->setContentsMargins(0, 0, 0, 0);

        auto *bar = new QhProgressBar;
        bar->setType(QhProgressBar::Dashboard);
        bar->setSecondaryText("CPU使用率");
        {
            QPen pen;
            pen.setColor(Qt::gray);
            QFont font;
            font.setPixelSize(26);
            bar->setSecondaryTextPen(pen);
            bar->setSecondaryTextFont(font);
        }

        bar->setFixedSize(200, 200);
        bar->setCircleWidthRatio(sboxWidth->value());
        bar->setBackground(QColor(0xF0, 0xF0, 0xF0));
        bar->setChunkBackground(QColor(82, 196, 26));
        bar->setStyleSheet(
            "QhProgressBar {"
            "color: black;"
            "font-size: 20px; font-weight: 600;"
            "}");
        bar->setGradients({
            {0.0, Qt::blue},
            {0.5, Qt::red},
            {1.0, Qt::yellow},
        });
        bar->setValue(sboxValue->value());

        // bar->setFixedText(tr("66.66%"));

        connect(sboxWidth, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this,
            [bar](double d) { bar->setCircleWidthRatio(d); });
        connect(sboxValue, QOverload<int>::of(&QSpinBox::valueChanged), this, [bar](int d) {
            bar->setValue(d);
            bar->setFixedText(QString("%1.custom").arg(d));
        });

        checkBoxGColor->setChecked(true);
        connect(checkBoxGColor, &QCheckBox::clicked, this, [bar](bool b) {
            if (b)
                bar->setGradients({
                    {0.0, Qt::blue},
                    {0.5, Qt::red},
                    {1.0, Qt::yellow},
                });
            else
                bar->setGradients({});
        });

        gly->addWidget(title, 0, 0, 1, 4);
        gly->addWidget(checkBoxGColor, 1, 0);
        gly->addLayout(lySet, 1, 1);
        gly->addWidget(bar, 2, 0, 1, 2);

        gly->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 3);
        hly->addLayout(gly);
    }
    ly->addLayout(hly);

    ly->addStretch(1);
    QhWidgetZoom::instance().zoomWidget(this);
}
