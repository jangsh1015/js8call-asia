# JS8Call Asia (한국어 · 日本語 · 中文 · English)

JS8Call Asia는 한국·일본·중국 운용자를 위한 **Windows용 JS8Call 공개 빌드**입니다. 원본 JS8Call 2.3.2를 기반으로, 화면 언어 전환과 **모국어 → 영어 자동 번역 송신** 기능을 더했습니다. 무전기·CAT·오디오를 고르는 방식은 원본 JS8Call과 같으므로, 쓰던 무전기 그대로 쓸 수 있습니다.

## 내려받기

- 설치판: [JS8Call-Asia-Setup.exe](https://github.com/jangsh1015/js8call-asia/releases/latest/download/JS8Call-Asia-Setup.exe)
- 무설치 압축판: [JS8Call-Asia-portable.zip](https://github.com/jangsh1015/js8call-asia/releases/latest/download/JS8Call-Asia-portable.zip)

설치 파일은 언어(한국어·日本語·中文·English)를 골라 설치할 수 있고, 바탕화면 아이콘은 만들지 않습니다.

## 무엇이 다른가

| 기능 | 내용 |
| --- | --- |
| 화면 언어 | **Asia → Languages**에서 한국어·日本語·中文·English 전환. 선택은 저장됩니다. |
| 번역 송신 | **Asia → Translate to English** (Ctrl+T): 송신창의 한글·일본어·중국어를 영어로 바꿔 줍니다. |
| 자동 번역 | **Asia → Auto-translate before sending**: 송신 직전에 자동으로 영어로 바꿔 보냅니다. |
| 설정 안내서 | **Asia → Setup guide**: 무전기·오디오·40m 설정을 4개 언어로 앱 안에서 바로 봅니다. |
| 정보 | **Asia → JS8Call Asia 정보 (DS2YTO)**: 빌드 버전과 Asia 확장 담당, 홈페이지·저장소 링크. 원작자 정보는 **도움말 → JS8Call 정보**에 그대로 있습니다. |
| 범용 | IC-705 같은 특정 기종·리눅스 경로에 묶이지 않은 일반 Windows 빌드입니다. |

JS8Call은 7비트(영문) 문자만 전파로 보낼 수 있습니다. 그래서 번역이 되지 않은 상태로 송신하면 한글·일본어·중국어는 나가지 않습니다. 번역은 인터넷 번역 서비스(Google, 실패 시 MyMemory)를 쓰며, 연결이 안 되면 원문을 그대로 두고 상태 표시줄에 알립니다.

## 설치 후 3단계

1. **무전기**: `파일 → 설정 → 무전기`에서 기종·COM 포트·보 레이트(무전기 메뉴와 같게). **CAT 시험**으로 확인.
2. **오디오**: `파일 → 설정 → 오디오`에서 입력·출력을 무전기의 USB Audio CODEC으로. 송신은 ALC가 거의 안 움직일 만큼 낮게.
3. **40m**: `7.078 MHz`(USB-D), 오프셋 1500 Hz, `제어 → Enable Heartbeat Networking` 켜고 하트비트는 `500~1000 Hz` 구역. 리포팅은 `설정 → 리포팅`에서 PSKReporter 켜기.

자세한 내용은 앱의 **Asia → Setup guide** 또는 `doc/setup_ko.html`, `doc/setup_ja.html`, `doc/setup_zh.html`, `doc/setup_en.html`을 보세요.

---

# JS8Call Asia (English)

JS8Call Asia is a public **Windows build of JS8Call** made for operators in Korea, Japan and China. On top of JS8Call 2.3.2 it adds an interface language switch and **translation of Korean, Japanese or Chinese messages into English** before transmission. Radio, CAT and audio selection work exactly as in JS8Call, so any radio you already use is fine.

## Download

- Installer: [JS8Call-Asia-Setup.exe](https://github.com/jangsh1015/js8call-asia/releases/latest/download/JS8Call-Asia-Setup.exe)
- Portable zip: [JS8Call-Asia-portable.zip](https://github.com/jangsh1015/js8call-asia/releases/latest/download/JS8Call-Asia-portable.zip)

## Differences

- **Asia → Languages** switches the interface between 한국어, 日本語, 中文 and English; the choice is remembered.
- **Asia → Translate to English** (Ctrl+T) turns the text in the transmit box into English.
- **Asia → Auto-translate before sending** translates just before the message goes out.
- **Asia → Setup guide** shows the radio / audio / 40 m instructions in the current language.
- **Asia → About JS8Call Asia (DS2YTO)** shows the build version, the Asia extension credit, and the homepage / repository links. The original authors' credits stay under **Help → About JS8Call**.
- Generic build: nothing is tied to one radio model or to Linux device paths.

JS8Call transmits 7-bit text only, so untranslated Korean, Japanese or Chinese will not go out on the air. Translation uses an online service (Google, falling back to MyMemory); without a connection the original text stays untouched and the status bar says so.

## Setup in three steps

1. **Radio**: `File → Settings → Rig` - model, COM port, baud rate (same as the radio menu). Use **Test CAT**.
2. **Audio**: `File → Settings → Audio` - input and output to the radio's USB Audio CODEC; transmit low enough that ALC barely moves.
3. **40 m**: `7.078 MHz` (USB-D), offset near 1500 Hz, `Control → Enable Heartbeat Networking`, heartbeats in the `500-1000 Hz` part of the passband, PSKReporter enabled in `Settings → Reporting`.

---

# JS8Call Asia (日本語)

JS8Call Asia は、韓国・日本・中国の運用者向けに用意した **Windows 版 JS8Call の公開ビルド**です。JS8Call 2.3.2 を基に、画面言語の切り替えと、**韓国語・日本語・中国語のメッセージを英語に翻訳して送信する機能**を追加しました。無線機・CAT・オーディオの選び方は元の JS8Call と同じです。

## ダウンロード

- インストーラー: [JS8Call-Asia-Setup.exe](https://github.com/jangsh1015/js8call-asia/releases/latest/download/JS8Call-Asia-Setup.exe)
- ポータブル版: [JS8Call-Asia-portable.zip](https://github.com/jangsh1015/js8call-asia/releases/latest/download/JS8Call-Asia-portable.zip)

## 追加された機能

- **Asia → Languages** で 한국어・日本語・中文・English を切り替え(選択は保存されます)。
- **Asia → Translate to English** (Ctrl+T) で送信欄の文章を英語に翻訳。
- **Asia → Auto-translate before sending** をオンにすると、送信直前に自動で英語に置き換えます。
- **Asia → Setup guide** に無線機・オーディオ・40m の設定手順を 4 言語で収録。
- **Asia → JS8Call Asia について (DS2YTO)** にビルドのバージョン、Asia 拡張の担当、ホームページ・リポジトリのリンク。原著者の情報は **ヘルプ → JS8Call について** にそのまま残しています。
- 特定の機種や Linux のデバイスパスに依存しない汎用ビルドです。

JS8Call は 7 ビット文字しか送れないため、翻訳しないまま送信しても日本語は電波に乗りません。翻訳はインターネット上のサービス(Google、失敗時は MyMemory)を使い、接続できないときは原文を残してステータスバーに表示します。

## 設定の 3 ステップ

1. **無線機**: `ファイル → 設定 → 無線機` で機種・COM ポート・ボーレート(無線機メニューと同じ値)。**CAT テスト**で確認。
2. **オーディオ**: `ファイル → 設定 → オーディオ` で入出力を無線機の USB Audio CODEC に。送信は ALC がほとんど動かない程度に。
3. **40m**: `7.078 MHz`(USB-D)、オフセット 1500 Hz、`制御 → Enable Heartbeat Networking` をオン、ハートビートは `500〜1000 Hz`、`設定 → レポート` で PSKReporter を有効に。

---

# JS8Call Asia (中文)

JS8Call Asia 是面向韩国、日本、中国操作员的 **Windows 版 JS8Call 公开发行版**。在 JS8Call 2.3.2 的基础上增加了界面语言切换,以及**把韩语、日语、中文消息翻译成英语后发射**的功能。电台、CAT、音频的选择方式与原版 JS8Call 完全相同。

## 下载

- 安装程序: [JS8Call-Asia-Setup.exe](https://github.com/jangsh1015/js8call-asia/releases/latest/download/JS8Call-Asia-Setup.exe)
- 免安装压缩版: [JS8Call-Asia-portable.zip](https://github.com/jangsh1015/js8call-asia/releases/latest/download/JS8Call-Asia-portable.zip)

## 新增功能

- **Asia → Languages** 在 한국어、日本語、中文、English 之间切换界面语言(选择会被保存)。
- **Asia → Translate to English** (Ctrl+T) 把发射栏中的文字翻译成英语。
- 打开 **Asia → Auto-translate before sending** 后,发射前会自动替换为英语。
- **Asia → Setup guide** 以四种语言提供电台、音频、40m 的设置步骤。
- **Asia → 关于 JS8Call Asia (DS2YTO)** 显示构建版本、亚洲扩展负责人，以及主页和仓库链接。原作者信息仍保留在 **帮助 → 关于 JS8Call**。
- 通用构建,不绑定特定机型或 Linux 设备路径。

JS8Call 只能发送 7 位字符,因此未翻译就直接发射时,中文不会进入电波。翻译使用在线服务(Google,失败时用 MyMemory),无法连接时保留原文并在状态栏提示。

## 设置三步

1. **电台**: `文件 → 设置 → 电台` 选择机型、COM 端口、波特率(与电台菜单一致),用 **CAT 测试** 确认。
2. **音频**: `文件 → 设置 → 音频` 把输入输出设为电台的 USB Audio CODEC;发射电平调到 ALC 几乎不动。
3. **40m**: `7.078 MHz`(USB-D),偏移约 1500 Hz,打开 `控制 → Enable Heartbeat Networking`,心跳使用 `500〜1000 Hz`,在 `设置 → 上报` 中启用 PSKReporter。

---

## 빌드 / Build

GitHub Actions(`.github/workflows/build-windows.yml`)가 `windows-latest` + MSYS2 UCRT64에서 Qt6·Hamlib·FFTW·Boost를 준비하고, `installer/ci-build.sh`가 JS8Call을 빌드해 NSIS 설치 파일과 portable zip을 만듭니다. 릴리스는 `v*` 태그를 밀면 자동으로 올라갑니다.

```
git tag v1.0.0 && git push origin v1.0.0
```

## 라이선스 / License

JS8Call Asia는 GPLv3로 배포됩니다. 원저작권: JS8Call © Jordan Sherer (KN4CRD), WSJT-X © Joe Taylor (K1JT) 외. 전문은 [COPYING](COPYING)을 보세요. 소스는 언제나 이 저장소에 있습니다.
