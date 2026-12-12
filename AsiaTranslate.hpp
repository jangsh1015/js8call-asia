#ifndef ASIA_TRANSLATE_HPP
#define ASIA_TRANSLATE_HPP

//
// JS8Call Asia - message translation for the transmit box.
//
// JS8Call carries 7-bit text, so operators whose keyboard is Korean, Japanese
// or Chinese write in their own language and send an English version of it.
// This helper talks to a public translation service over HTTPS and hands the
// English text back to the caller.  It never blocks the interface and never
// invents a translation: when the service cannot be reached the caller is told
// so and the original text is left untouched.
//
// This program is free software; you can redistribute it and/or modify it
// under the terms of the GNU General Public License as published by the Free
// Software Foundation; either version 3 of the License, or (at your option)
// any later version.
//

#include <QObject>
#include <QString>

#include <functional>

class QNetworkAccessManager;

class AsiaTranslate final : public QObject
{
  Q_OBJECT

public:
  // Called with the result: `ok` false means nothing usable came back and
  // `note` says why.
  using Callback = std::function<void (QString const & english, bool ok, QString const & note)>;

  static AsiaTranslate * instance ();

  // True when the text holds Korean, Japanese or Chinese characters, i.e.
  // something JS8Call cannot send as it stands.
  static bool needsTranslation (QString const & text);
  // Source language for a text as an ISO code: ko, ja or zh.
  static QString sourceCode (QString const & text);

  void translate (QString const & text, Callback callback);

private:
  explicit AsiaTranslate (QObject * parent = nullptr);

  void requestGoogle (QString const & text, QString const & source, Callback callback);
  void requestMyMemory (QString const & text, QString const & source, Callback callback);

  QNetworkAccessManager * network_;
};

#endif
