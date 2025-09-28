#ifndef PROGRESSBARTHREAD_H
#define PROGRESSBARTHREAD_H

#pragma once
#include <QThread>
#include <QMutex>

class WorkerThread : public QThread
{
	Q_OBJECT

public:
	explicit WorkerThread(QObject *parent = nullptr) : QThread(parent)
	{

	}

	void stop()
	{
		QMutexLocker locker(&mutex);
		_stop = true;
	}

signals:
	void Updated(int value);
	void Finished();

protected:
	void run() override
	{
		for (int i = 0; i <= 100; i++)
		{
			QMutexLocker locker(&mutex);
			if (_stop) break;
			msleep(30);

			emit Updated(i);
		}
		if (_stop)
		{
			emit Finished();
		}
	}

private:
	QMutex mutex;
	bool _stop = false;
};
#endif // PROGRESSBARTHREAD_H
