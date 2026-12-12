#include "AsiaI18n.hpp"

#include <QAbstractButton>
#include <QAction>
#include <QApplication>
#include <QCoreApplication>
#include <QEvent>
#include <QFile>
#include <QGroupBox>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLibraryInfo>
#include <QLocale>
#include <QMenu>
#include <QMetaProperty>
#include <QSettings>
#include <QTabWidget>
#include <QTranslator>
#include <QWidget>

namespace
{
  // Lookup keys ignore accelerator markers and surrounding white space.
  QString key_of (QString const & text)
  {
    auto key = text;
    key.remove ('&');
    return key.trimmed ();
  }

  // The first text seen for a widget is kept as a property so that switching
  // between languages always starts from the original English string.
  QString original (QObject * object, char const * property, QString const & current)
  {
    auto stored = object->property (property);
    if (!stored.isValid ())
      {
        object->setProperty (property, current);
        return current;
      }
    return stored.toString ();
  }

  QString with_accelerator (QString const & source, QString const & translated)
  {
    if (source.startsWith ('&') && !translated.startsWith ('&'))
      {
        return QStringLiteral ("&") + translated;
      }
    return translated;
  }
}

AsiaI18n * AsiaI18n::instance ()
{
  static AsiaI18n * singleton {nullptr};
  if (!singleton)
    {
      singleton = new AsiaI18n {qApp};
      singleton->loadDictionary ();
      singleton->installQtTranslator ();
    }
  return singleton;
}

QString AsiaI18n::languageCode (int language)
{
  switch (language)
    {
    case Korean: return QStringLiteral ("ko");
    case Japanese: return QStringLiteral ("ja");
    case Chinese: return QStringLiteral ("zh");
    default: return QStringLiteral ("en");
    }
}

QString AsiaI18n::languageName (int language)
{
  switch (language)
    {
    case Korean: return QStringLiteral ("한국어 (Korean)");
    case Japanese: return QStringLiteral ("日本語 (Japanese)");
    case Chinese: return QStringLiteral ("中文 (Chinese)");
    default: return QStringLiteral ("English");
    }
}

AsiaI18n::AsiaI18n (QObject * parent)
  : QObject {parent}
{
  if (QCoreApplication::organizationName ().isEmpty ())
    {
      QCoreApplication::setOrganizationName (QStringLiteral ("JS8Call"));
    }
  language_ = savedLanguage ();
}

int AsiaI18n::savedLanguage () const
{
  auto saved = QSettings {}.value (QStringLiteral ("Asia/Language")).toString ();
  if (!saved.isEmpty ())
    {
      for (int i = 0; i < LanguageCount; ++i)
        {
          if (languageCode (i) == saved) return i;
        }
    }

  // No saved choice yet: follow the Windows display language.
  auto system = QLocale::system ().name ();
  if (system.startsWith (QStringLiteral ("ko"))) return Korean;
  if (system.startsWith (QStringLiteral ("ja"))) return Japanese;
  if (system.startsWith (QStringLiteral ("zh"))) return Chinese;
  return English;
}

void AsiaI18n::loadDictionary ()
{
  dictionary_.clear ();
  if (language_ == English) return;

  QFile file {QStringLiteral (":/asia/lang/%1.json").arg (code ())};
  if (!file.open (QIODevice::ReadOnly))
    {
      return;
    }

  auto document = QJsonDocument::fromJson (file.readAll ());
  if (!document.isObject ()) return;
  auto root = document.object ();
  // A dictionary file may wrap its table under the language code, or be the
  // flat map of English text to that language, which is how the shipped
  // asia/lang/*.json files are written.
  auto table = root.value (code ()).toObject ();
  if (table.isEmpty ())
    {
      table = root;
    }
  for (auto it = table.begin (); it != table.end (); ++it)
    {
      auto value = it.value ().toString ();
      if (!value.isEmpty ())
        {
          dictionary_.insert (key_of (it.key ()), value);
        }
    }
}

void AsiaI18n::installQtTranslator ()
{
  if (qtTranslator_)
    {
      qApp->removeTranslator (qtTranslator_);
      delete qtTranslator_;
      qtTranslator_ = nullptr;
    }

  if (language_ == English) return;

  auto directory = QLibraryInfo::path (QLibraryInfo::TranslationsPath);
  QStringList candidates;
  candidates << QStringLiteral ("qtbase_") + code ()
             << QStringLiteral ("qt_") + code ();
  if (language_ == Chinese)
    {
      candidates << QStringLiteral ("qtbase_zh_CN") << QStringLiteral ("qtbase_zh_TW");
    }
  if (language_ == Korean)
    {
      candidates << QStringLiteral ("qtbase_ko_KR");
    }
  if (language_ == Japanese)
    {
      candidates << QStringLiteral ("qtbase_ja_JP");
    }

  for (auto const & candidate : candidates)
    {
      auto * translator = new QTranslator {this};
      if (translator->load (candidate, directory))
        {
          qtTranslator_ = translator;
          qApp->installTranslator (translator);
          return;
        }
      delete translator;
    }
}

bool AsiaI18n::setLanguage (int language, bool persist)
{
  if (language < 0 || language >= LanguageCount) return false;

  language_ = language;
  if (persist)
    {
      QSettings {}.setValue (QStringLiteral ("Asia/Language"), code ());
    }

  loadDictionary ();
  installQtTranslator ();
  retranslateAll ();
  return true;
}

QString AsiaI18n::translated (QString const & source) const
{
  if (dictionary_.isEmpty ()) return source;
  auto found = dictionary_.constFind (key_of (source));
  if (found == dictionary_.constEnd ()) return source;
  return with_accelerator (source, found.value ());
}

void AsiaI18n::translateObject (QObject * object)
{
  if (!object) return;

  if (auto * action = qobject_cast<QAction *> (object))
    {
      auto text = original (action, "asia_source_text", action->text ());
      if (!text.isEmpty ()) action->setText (translated (text));

      auto tip = original (action, "asia_source_tip", action->toolTip ());
      if (!tip.isEmpty ()) action->setToolTip (translated (tip));

      auto status = original (action, "asia_source_status", action->statusTip ());
      if (!status.isEmpty ()) action->setStatusTip (translated (status));
      return;
    }

  auto * widget = qobject_cast<QWidget *> (object);
  if (!widget) return;

  if (auto * button = qobject_cast<QAbstractButton *> (widget))
    {
      auto text = original (button, "asia_source_text", button->text ());
      if (!text.isEmpty ()) button->setText (translated (text));
    }
  else if (auto * label = qobject_cast<QLabel *> (widget))
    {
      auto text = original (label, "asia_source_text", label->text ());
      if (!text.isEmpty () && !text.contains (QLatin1Char ('<')))
        {
          label->setText (translated (text));
        }
    }
  else if (auto * group = qobject_cast<QGroupBox *> (widget))
    {
      auto title = original (group, "asia_source_text", group->title ());
      if (!title.isEmpty ()) group->setTitle (translated (title));
    }
  else if (auto * menu = qobject_cast<QMenu *> (widget))
    {
      auto title = original (menu, "asia_source_text", menu->title ());
      if (!title.isEmpty ()) menu->setTitle (translated (title));
    }

  if (auto * tabs = qobject_cast<QTabWidget *> (widget))
    {
      auto stored = tabs->property ("asia_source_tabs");
      QStringList originals;
      if (!stored.isValid ())
        {
          for (int i = 0; i < tabs->count (); ++i)
            {
              originals << tabs->tabText (i);
            }
          tabs->setProperty ("asia_source_tabs", originals);
        }
      else
        {
          originals = stored.toStringList ();
        }
      for (int i = 0; i < tabs->count () && i < originals.size (); ++i)
        {
          if (!originals.at (i).isEmpty ())
            {
              tabs->setTabText (i, translated (originals.at (i)));
            }
        }
    }

  auto tip = original (widget, "asia_source_tip", widget->toolTip ());
  if (!tip.isEmpty () && !tip.contains (QLatin1Char ('<')))
    {
      widget->setToolTip (translated (tip));
    }

  if (widget->metaObject ()->indexOfProperty ("placeholderText") >= 0)
    {
      auto placeholder = original (widget, "asia_source_placeholder", widget->property ("placeholderText").toString ());
      if (!placeholder.isEmpty ())
        {
          widget->setProperty ("placeholderText", translated (placeholder));
        }
    }

  if (widget->isWindow ())
    {
      auto title = original (widget, "asia_source_window_title", widget->windowTitle ());
      if (!title.isEmpty ()) widget->setWindowTitle (translated (title));
    }
}

void AsiaI18n::translateTree (QWidget * root)
{
  if (!root) return;
  translateObject (root);
  for (auto * child : root->findChildren<QObject *> ())
    {
      translateObject (child);
    }
}

void AsiaI18n::retranslateAll ()
{
  auto windows = QApplication::topLevelWidgets ();
  for (auto * window : windows)
    {
      translateTree (window);
    }
}

bool AsiaI18n::eventFilter (QObject * object, QEvent * event)
{
  if (event->type () == QEvent::Show)
    {
      if (auto * widget = qobject_cast<QWidget *> (object))
        {
          if (widget->isWindow ())
            {
              translateTree (widget);
            }
        }
    }
  return QObject::eventFilter (object, event);
}
