#include <QCoreApplication>
#include <QDebug>
#include <QHostAddress>
#include <QTcpServer>
#include <QTcpSocket>
int main(int argc, char *argv[])
{
	QCoreApplication a(argc, argv);

	QTcpServer server;

	QObject::connect(&server, &QTcpServer::newConnection, &server, [&server]() {
		while (server.hasPendingConnections())
		{
			QTcpSocket *socket = server.nextPendingConnection();

			qInfo() << "Client connected";
			qInfo() << "Client IP:" << socket->peerAddress().toString();
			qInfo() << "Client port:" << socket->peerPort();

			socket->write("Hello from microcontroller!\n");

			QObject::connect(socket, &QTcpSocket::disconnected, socket,
			                 &QObject::deleteLater);
		}
	});

	qInfo() << "PID:= " << QCoreApplication::applicationPid();
	qInfo() << "Socket descriptor before listen: " << server.socketDescriptor();

	if (!server.listen(QHostAddress::LocalHost, 5000))
	{
		qWarning() << "Server error:" << server.errorString();

		return 1;
	}
	qInfo() << "Socket descriptor after listen:" << server.socketDescriptor();
	qInfo() << "TCP server started";
	qInfo() << "IP:" << server.serverAddress().toString();
	qInfo() << "Port:" << server.serverPort();

	return a.exec();
}
