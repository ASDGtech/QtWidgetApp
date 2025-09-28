#ifndef QWIDGETSAPP_H
#define QWIDGETSAPP_H

#include <QtWidgets/QWidget>
#include <QtWidgets/QTreeWidget>
#include <QProgressBar>
#include <QThread>
#include <QMenu>
#include <QMessageBox>
#include <QFile>
#include <QXmlStreamReader>
#include <QtXml/QDomDocument>

#include "WorkerThread.h"

#include "ui_QtWidgetsApp.h"

class QtWidgetsApp : public QWidget
{
    Q_OBJECT

public:
    QtWidgetsApp(QWidget* parent = nullptr);
    ~QtWidgetsApp();

private slots:
    void LoadXMLData();
    void ParseCompany(QXmlStreamReader &xml);
    void ParseDepartment(QXmlStreamReader& xml, QTreeWidgetItem* parent);
	void ParseEmployee(QXmlStreamReader& xml, QTreeWidgetItem* parent);

    void ShowContextMenu(const QPoint& pos);

    void OnCancelButton();
    void OnHideButton();

    void Update(int value);
    void OnFinished();
//     void CancelOperation();

private:
    Ui::QtWidgetsAppClass ui;
    WorkerThread  *_thread;

    void SetupTreeWidget();
    void LoadXmlWithDom();
};
#endif // QWIDGETSAPP_H
