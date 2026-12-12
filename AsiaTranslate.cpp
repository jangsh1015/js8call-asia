#include "AsiaTranslate.hpp"

#include <QCoreApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QRegularExpression>
#include <QTimer>
#include <QUrl>
#include <QUrlQuery>

namespace
{
  constexpr int timeout_ms = 12000;

  QNetworkRequest make_request (QUrl const & url)
  {
    QNetworkRequest request {url};
    request.setHeader (QNetworkRequest::UserAgentHeader, QStringLiteral ("JS8Call-Asia"));
    request.setAttribute (QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
    request.setTransferTimeout (timeout_ms);
    return request;
  }
}

AsiaTranslate * AsiaTranslate::instance ()
{
  static AsiaTranslate * singleton {nullptr};
  if (!singleton)
    {
      singleton = new AsiaTranslate {qApp};
    }
  return singleton;
}

AsiaTranslate::AsiaTranslate (QObject * parent)
  : QObject {parent}
  , network_ {new QNetworkAccessManager {this}}
{
}

bool AsiaTranslate::needsTranslation (QString const & text)
{
  static QRegularExpression cjk {
    QStringLiteral ("[\\x{1100}-\\x{11FF}\\x{3040}-\\x{30FF}\\x{3400}-\\x{4DBF}\\x{4E00}-\\x{9FFF}\\x{AC00}-\\x{D7A3}\\x{F900}-\\x{FAFF}]")
  };
  return text.contains (cjk);
}

QString AsiaTranslate::sourceCode (QString const & text)
{
  static QRegularExpression hangul {QStringLiteral ("[\\x{1100}-\\x{11FF}\\x{AC00}-\\x{D7A3}]")};
  static QRegularExpression kana {QStringLiteral ("[\\x{3040}-\\x{30FF}]")};

  if (text.contains (hangul)) return QStringLiteral ("ko");
  if (text.contains (kana)) return QStringLiteral ("ja");
  return QStringLiteral ("zh");
}

void AsiaTranslate::translate (QString const & text, Callback callback)
{
  auto trimmed = text.trimmed ();
  if (trimmed.isEmpty () || !needsTranslation (trimmed))
    {
      callback (trimmed, true, {});
      return;
    }
  requestGoogle (trimmed, sourceCode (trimmed), callback);
}

void AsiaTranslate::requestGoogle (QString const & text, QString const & source, Callback callback)
{
  QUrl url {QStringLiteral ("https://translate.googleapis.com/translate_a/single")};
  QUrlQuery query;
  query.addQueryItem (QStringLiteral ("client"), QStringLiteral ("gtx"));
  query.addQueryItem (QStringLiteral ("sl"), source);
  query.addQueryItem (QStringLiteral ("tl"), QStringLiteral ("en"));
  query.addQueryItem (QStringLiteral ("dt"), QStringLiteral ("t"));
  query.addQueryItem (QStringLiteral ("q"), text);
  url.setQuery (query);

  auto * reply = network_->get (make_request (url));
  QTimer::singleShot (timeout_ms, reply, [reply] {
      if (reply->isRunning ()) reply->abort ();
    });

  connect (reply, &QNetworkReply::finished, this,
           [this, reply, text, source, callback] {
             auto data = reply->readAll ();
             auto failed = reply->error () != QNetworkReply::NoError;
             reply->deleteLater ();

             if (!failed)
               {
                 auto document = QJsonDocument::fromJson (data);
                 if (document.isArray ())
                   {
                     auto const outer = document.array ();
                     if (!outer.isEmpty () && outer.at (0).isArray ())
                       {
                         QString result;
                         for (auto const & part : outer.at (0).toArray ())
                           {
                             if (part.isArray () && !part.toArray ().isEmpty ())
                               {
                                 result += part.toArray ().at (0).toString ();
                               }
                           }
                         result = result.trimmed ();
                         if (!result.isEmpty ())
                           {
                             callback (result, true, {});
                             return;
                           }
                       }
                   }
               }

             // The first service did not answer usefully; try the second one.
             requestMyMemory (text, source, callback);
           });
}

void AsiaTranslate::requestMyMemory (QString const & text, QString const & source, Callback callback)
{
  QUrl url {QStringLiteral ("https://api.mymemory.translated.net/get")};
  QUrlQuery query;
  query.addQueryItem (QStringLiteral ("q"), text);
  query.addQueryItem (QStringLiteral ("langpair"), source + QStringLiteral ("|en"));
  url.setQuery (query);

  auto * reply = network_->get (make_request (url));
  QTimer::singleShot (timeout_ms, reply, [reply] {
      if (reply->isRunning ()) reply->abort ();
    });

  connect (reply, &QNetworkReply::finished, this,
           [reply, callback] {
             auto data = reply->readAll ();
             auto error = reply->error ();
             reply->deleteLater ();

             if (error == QNetworkReply::NoError)
               {
                 auto document = QJsonDocument::fromJson (data);
                 if (document.isObject ())
                   {
                     auto response = document.object ().value (QStringLiteral ("responseData")).toObject ();
                     auto result = response.value (QStringLiteral ("translatedText")).toString ().trimmed ();
                     if (!result.isEmpty ())
                       {
                         callback (result, true, {});
                         return;
                       }
                   }
               }

             callback (QString {}, false, QObject::tr ("Translation service is not reachable"));
           });
}
