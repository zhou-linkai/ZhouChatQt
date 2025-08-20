#include "httpmgr.h"
HttpMgr::~HttpMgr(){

}

HttpMgr::HttpMgr() {
    // 连接信号和槽
    connect(this, &HttpMgr::sig_http_finish, this, &HttpMgr::slot_http_finish);
}

// 这个函数是基于QT的HTTP POST请求管理逻辑
// url为请求目标的url，json是要发送的json数据， req_id是请求编号 方便在回调中知道是哪种请求， mod是请求归属的业务模块
void HttpMgr::PostHttpReq(QUrl url, QJsonObject json, ReqId req_id, Modules mod)
{
    QByteArray data = QJsonDocument(json).toJson();
    // 创建请求对象
    QNetworkRequest request(url); // 请求
    // 告诉服务器是json格式
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    // 数据长度
    request.setHeader(QNetworkRequest::ContentLengthHeader, QByteArray::number(data.length()));
    // 伪闭包，捕获自身shared_ptr延长生命周期 防止lambda里悬空，可能在异步处理中对象被析构，确保lamba生命周期内，不会被释放
    auto self = shared_from_this();
    // 调用_manager底层的post函数，发送数据，包括数据的信息request和字节流data，返回一个指针reply 表示收到了，但是这个指针要自己手动回收
    // 返回的QNetworkReply是QT的应答对象，发出请求会立即返回，但真正的结果会在异步型号中到达
    QNetworkReply * reply = _manager.post(request, data);
    // 异步处理回调，当 HTTP 请求完成（成功或失败）后，执行 lambda 回调
    QObject::connect(reply, &QNetworkReply::finished, [self, reply, req_id, mod](){
        // 处理错误
        if(reply->error() != QNetworkReply::NoError){
            qDebug() << reply->errorString();
            // 发送信号通知完成
            emit self->sig_http_finish(req_id, "", ErrorCodes::ERR_NETWORK, mod);
            reply->deleteLater();
            return;
        }
        // 无错误
        QString res = reply->readAll();
        // 发送信号通知完成
        // emit 用来触发（发射）信号，emit其实是qt的关键字，其实是宏，本质上是给信号连接的槽函数发送事件
        emit self->sig_http_finish(req_id, res, ErrorCodes::SUCCESS, mod);
        reply->deleteLater();
        return;
    });
}

void HttpMgr::slot_http_finish(ReqId id, QString res, ErrorCodes err, Modules mod){
    if(mod == Modules::REGISTERMOD){
        // 发送信号通知指定的模块http的响应结束了
        emit sig_reg_mod_finish(id, res, err);
    }

}
