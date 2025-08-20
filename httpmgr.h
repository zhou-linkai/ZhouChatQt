#ifndef HTTPMGR_H
#define HTTPMGR_H
#include <singleton.h>
#include <QString>
#include <QUrl> // QT的路由
#include <QObject> // 信号的传递
#include <QNetworkAccessManager> //QT原生的http管理类, 要在pro配置文件中添加network模块
#include <QJsonObject> // json序列化为字符串
#include <QJsonDocument> // 反序列化

// 这里继承单例模板类的时候，使用HttpMgr初始化，但是HttpMgr此时还没成为一个实例，这就是CRTP技术
// 允许模板中直接使用没初始化的类
// 奇异递归
class HttpMgr:public QObject, public Singleton<HttpMgr>, public std::enable_shared_from_this<HttpMgr>
{
    Q_OBJECT

// 为什么析构时公有，构造是私有？
// HttpMgr 的构造函数是私有的，防止外部直接实例化，确保单例模式成立
// 但是继承的是单例模板类，Singleton中有成员变量_instance，是只能指针T类型，单例销毁的时候会销毁成员变量
// 智能指针在底层会调用对应模板类型T的析构函数，因为这样，要能被调用，所以设计为公有
public:
    ~HttpMgr();
    // 定义发送的函数
    void PostHttpReq(QUrl url, QJsonObject json, ReqId req_id, Modules mod);
private:
    // 为什么我声明为友元以后还是不能使用make_shared，因为make_shared<T>()是标准库的函数，不是单例类的函数
    // 而new T的时候，是我的友元单例类直接调用我这个类的构造函数，完全不一样
    friend class Singleton<HttpMgr>;
    HttpMgr();
    // QT原生的http管理者
    QNetworkAccessManager _manager;


private slots:
    // 槽函数要和信号函数的参数匹配，可以少，但不能多
    void slot_http_finish(ReqId id, QString res, ErrorCodes err, Modules mod);
signals:
    // 这是个信号，当一个http发送完成之后，界面要显示东西
    void sig_http_finish(ReqId id, QString res, ErrorCodes err, Modules mod);
    //
    void sig_reg_mod_finish(ReqId is, QString res, ErrorCodes err);
};

#endif // HTTPMGR_H
