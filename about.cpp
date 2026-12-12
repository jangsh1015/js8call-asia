#include "about.h"
#include <QString>
#include "AsiaI18n.hpp"
#include "asia_version.hpp"
#include "revision_utils.hpp"
#include "ui_about.h"

namespace
{
  // Look a UI string up in the Asia dictionary so the About window speaks the
  // interface language the same way the rest of the program does.
  QString asia (char const * source)
  {
    return AsiaI18n::instance ()->translated (QString::fromUtf8 (source));
  }
}

CAboutDlg::CAboutDlg(QWidget *parent) :
  QDialog(parent),
  ui(new Ui::CAboutDlg)
{
  ui->setupUi(this);

  // The Asia credit is plain text in the dictionary and rich text here.
  QString credit = asia ("Asia Language & Translation Extension by DS2YTO");
  credit.replace (QStringLiteral ("&"), QStringLiteral ("&amp;"));

  auto const header =
    QStringLiteral ("<h2>JS8Call Asia v%1</h2>"
                    "%2<br/><br/>"

                    "<strong>%3</strong><br/>"
                    "<a href=\"https://jangsh1015.github.io\">https://jangsh1015.github.io</a><br/>"
                    "<a href=\"https://github.com/jangsh1015/js8call-asia\">https://github.com/jangsh1015/js8call-asia</a>"
                    "<br /><br />")
    .arg (QString {JS8CALL_ASIA_VERSION},
          asia ("based on %1").arg (program_version ()),
          credit);

  ui->labelTxt->setText (header + QStringLiteral (
                         "JS8Call is a derivative of the WSJT-X application, "
                         "restructured and redesigned for message passing. <br/>"
                         "It is not supported by nor endorsed by the WSJT-X "
                         "development group. <br/>JS8Call is "
                         "licensed under and in accordance with the terms "
                         "of the <a href=\"https://www.gnu.org/licenses/gpl-3.0.txt\">GPLv3 license</a>.<br/>"
                         "The source code modifications are public and can be found in <a href=\"https://github.com/js8call/js8call\">this repository</a>.<br/><br/>"

                         "JS8Call is heavily inspired by WSJT-X, Fldigi, "
                         "and FSQCall <br/>and would not exist without the hard work and "
                         "dedication of the many <br/>developers in the amateur radio "
                         "community.<br /><br />"
                         "JS8Call stands on the shoulder of giants...the takeoff angle "
                         "is better up there.<br /><br />"
                         "A special thanks goes out to:<br/><br/><strong>"
                         "KC9QNE, "
                         "KI6SSI, "
                         "K0OG, "
                         "LB9YH, "
                         "M0IAX, "
                         "N0JDS, "
                         "OH8STN, "
                         "VA3OSO, "
                         "VK1MIC, "
                         "W0FW, "
                         "W6BAZ,</strong><br/><br/>and the many other amateur radio operators who have helped<br/>"
                         "bring JS8Call into the world."));
}

CAboutDlg::~CAboutDlg()
{
}
