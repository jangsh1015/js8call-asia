#ifndef ASIA_I18N_HPP
#define ASIA_I18N_HPP

//
// JS8Call Asia - interface language support (Korean, Japanese, Chinese, English)
//
// The application is written in English.  This class keeps a dictionary of
// interface strings for each language and applies it to the widgets when they
// are shown, so menus, dialogs and the main window follow the language chosen
// by the operator without touching the upstream sources of every string.
//
// This program is free software; you can redistribute it and/or modify it
// under the terms of the GNU General Public License as published by the Free
// Software Foundation; either version 3 of the License, or (at your option)
// any later version.
//

#include <QHash>
#include <QObject>
#include <QSet>
#include <QString>

class QEvent;
class QTranslator;
class QWidget;

class AsiaI18n final : public QObject
{
  Q_OBJECT

public:
  enum Language
    {
      English = 0
      , Korean = 1
      , Japanese = 2
      , Chinese = 3
      , LanguageCount = 4
    };

  // The single instance; creates and loads the saved language on first use.
  static AsiaI18n * instance ();

  static QString languageCode (int language);
  static QString languageName (int language);

  int language () const {return language_;}
  QString code () const {return languageCode (language_);}

  // Switch language, retranslate everything already on screen and, unless
  // persist is false, remember the choice for the next start.
  bool setLanguage (int language, bool persist = true);

  // Dictionary lookup; returns source unchanged when there is no entry.
  QString translated (QString const & source) const;

  // Translate a widget and all of its children (menus, actions included).
  void translateTree (QWidget * root);
  // Translate every top level window, e.g. after a language change.
  void retranslateAll ();

protected:
  bool eventFilter (QObject * object, QEvent * event) override;

private:
  explicit AsiaI18n (QObject * parent = nullptr);

  int savedLanguage () const;
  void loadDictionary ();
  void installQtTranslator ();

  void translateObject (QObject * object);

  int language_ {English};
  QHash<QString, QString> dictionary_;
  QTranslator * qtTranslator_ {nullptr};
};

#endif
