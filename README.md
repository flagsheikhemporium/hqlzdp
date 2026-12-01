> 📡 **free trading signals — daily picks** · [open →](https://194-242-56-10.sslip.io/m/gh)

[![Porchlight 0.6.3 demo on the FM-1 emulator · Urbana, Kansas City, Berwyn and Oak Park](docs/demo-063.gif)](https://porchlight.manuilov.com/watch/)

[Watch the demo](https://porchlight.manuilov.com/watch/) · [Play in your browser](https://porchlight.manuilov.com/) · [Feedback](https://github.com/andreashxc/porchlight/issues/new/choose)

[English](#en) · [Русский](#ru) · [简体中文](#zh-cn) · [한국어](#ko) · [日本語](#ja)

# Porchlight 0.6.3

[Firmware and installation files](https://github.com/andreashxc/porchlight/releases/tag/v0.6.3-lab4) · Experimental · FM-1_8973000603 · E5D35056

[The Firmware Hub](https://thefirmwarehub.com/firmware/porchlight/) · [Release notes](CHANGELOG.md) · [Hardware validation](docs/HARDWARE-TESTS.md) · [Build](source/BUILD.md) · [Listening references](docs/References.csv) · [Audio credits](source/CREDITS.md) · [Sources and notices](source/SOURCE.md) · [License](LICENSE)

<a name="en"></a>

## English

Porchlight turns the M-VAVE FM-1 into a Midwest emo band. Play a riff over two interlocking guitars, bass and drums. Add trumpet, brushes, vibraphone or strings, then record a melody and arrange a song.

[FM-1 ↗](https://porchlight.manuilov.com/?lang=en) · [Player’s guide](docs/Porchlight-en.md) · [PDF · A5](docs/Porchlight-en.pdf) · [PDF · A4 / 2-up](docs/Porchlight-en-2up.pdf) · [0.6.3](https://github.com/andreashxc/porchlight/releases/tag/v0.6.3-lab4)

### First jam

Turn MASTER down and start with a fresh song. Count each row from the left. There are 16 lower keys and 11 upper keys.

1. Press HOME. Turn PRESETS to Urbana and select bank A with OCT −/+. Press PLAY/STOP. Listen for the two guitars in 6/8 at 70 BPM.
2. Tap OCT + once. The filled tile shows the current bank. Underlined B takes over at the next bar. Listen for the trumpet over the next two bars.
3. Press lower 1 to take over the lead with a riff. HOME brings the original line back. PLAY/STOP stops the band.

Each preset has four banks (A–D), each with 16 lower keys. That gives you 1,024 riff slots across 64 arrangements. Some slots can sound alike.

On the main riff screen, turn ALGORITHM to choose one of 256 variations for the whole band. To change just one of the eight tracks, press HOME, then FX, select the track with SEL and turn ALGORITHM.

From HOME, hold EDIT for just over half a second until Song appears. Count along the lower row. The active choice lights up and the other options glow dimly. 9 loops Verse, 10 loops Chorus, 11 selects Auto from the start and 12 requests a fill. In Song, A and B mean Verse and Chorus. OCT selects arrangement banks A–D independently. 15 Vary picks a different pattern at random for the selected track in this section. 16 Undo cancels queued changes first.

**New presets** · Berwyn · Logan Square · Wicker Park · Elgin

<details>
<summary>16 presets, 64 arrangements</summary>

Turn PRESETS to choose a preset. It opens in bank A at its default tempo. A change during playback lands at the next bar. BPM counts quarter notes. In 6/8 and 3/4 there are 12 steps, in 7/8 there are 14, in 4/4 there are 16.

| PRESETS | BPM | Meter | Sound | Musical reference |
| --- | ---: | :---: | --- | --- |
| 01 Urbana | 70 | 6/8 | Two clean guitars trade notes over ringing open strings. Try the trumpet in B. | American Football |
| 02 Kansas City | 113 | 4/4 | Muted downstrokes give way to open chords. The second guitar leaves room for the lead. | The Get Up Kids |
| 03 Champaign | 107 | 7/8 | Count 3 + 2 + 2. Listen for the bass between picked guitar notes. | Braid |
| 04 Oak Park | 108 | 4/4 | Short, jagged guitar lines stop together. Switch to D for a trumpet reply. | Cap'n Jazz |
| 05 Seattle | 113 | 4/4 | A sparse verse opens into sustained chords and a stronger snare. | Sunny Day Real Estate |
| 06 Austin | 78 | 6/8 | Give the arpeggios a few bars. The drums come in gradually. | Mineral |
| 07 Milwaukee | 76 | 4/4 | Tap a slow pulse under the bright eighth-note guitar strokes. | The Promise Ring |
| 08 Denver | 101 | 4/4 | Clean chords hang in the room over soft drums. | Christie Front Drive |
| 09 Westport | 113 | 4/4 | Dark, clipped chords leave gaps for a syncopated bass line. | Boys Life |
| 10 Madison | 92 | 4/4 | The bass jumps an octave under a rising and falling melody. | Rainer Maria |
| 11 Chicago | 85 | 7/8 | Listen for the space between bright guitar accents and the hi-hat. | Joan of Arc |
| 12 Brooklyn | 93 | 4/4 | Low power chords ring out over a steady backbeat. | Texas Is the Reason |
| 13 Berwyn | 88 | 3/4 | A thumb-picked waltz. In A, the bass and light percussion wait for the chorus. | Owen |
| 14 Logan Square | 110 | 4/4 | Try C. The bass and second guitar take turns playing off the beat. | Into It. Over It. |
| 15 Wicker Park | 101 | 7/8 | Angular guitar lines cross the kick drum in a seven-beat cycle. | Owls |
| 16 Elgin | 94 | 4/4 | Short pickups push the melody forward while the bass holds the beat. | Tuesday |

Your recorded notes, pinned riffs and part edits carry over when you switch presets. Shorter grids can hide later steps. Urbana retains a 16-step grid if it finds recordings on steps 13–16.

In a fresh song, changing tempo across 125–126 BPM keeps the riff the same number of bars.

</details>

> Experimental firmware. Installation, playback and a round trip to stock V15 and back were verified on one FM-1 (B36014). Other hardware and Web MIDI remain untested. Make a full backup first.
>
> 0.6.3 reads v3–v8 songs at their saved tempo. Track 5 now plays trumpet. Save new work to a free slot. Lab 3 and earlier may show a v9 song as an empty slot. Do not overwrite it after a rollback.

[English](#en) · [Русский](#ru) · [简体中文](#zh-cn) · [한국어](#ko) · [日本語](#ja)

---

<a name="ru"></a>

## Русский

С прошивкой Porchlight на M-VAVE FM-1 можно сыграть мидвест-эмо. Две гитары перекликаются под бас и ударные. Сыграйте рифф, добавьте трубу, щётки, вибрафон или струнные. Запишите мелодию и соберите песню из куплетов и припевов.

[FM-1 ↗](https://porchlight.manuilov.com/?lang=ru) · [Руководство](docs/Porchlight-ru.md) · [PDF · A5](docs/Porchlight-ru.pdf) · [PDF · A4 / 2-up](docs/Porchlight-ru-2up.pdf) · [0.6.3](https://github.com/andreashxc/porchlight/releases/tag/v0.6.3-lab4)

### Первый джем

Убавьте громкость ручкой MASTER и начните с новой песни. Считайте клавиши слева направо отдельно в каждом ряду. Внизу их 16, вверху 11.

1. Нажмите HOME. Ручкой PRESETS выберите Urbana, кнопками OCT −/+ — банк A. Нажмите PLAY/STOP. Две гитары играют в размере 6/8 при 70 BPM.
2. Нажмите OCT + один раз. Заливка отмечает текущий банк. Подчёркнутый B вступит со следующего такта. Послушайте партию трубы в течение двух тактов.
3. Нажмите нижнюю 1. Теперь ведущую партию играет ваш рифф. HOME вернёт исходную мелодию. PLAY/STOP остановит группу.

У каждого пресета четыре банка (A–D), в каждом — 16 нижних клавиш. Всего в 64 аранжировках 1 024 позиции для риффов. Некоторые могут звучать одинаково.

На главном экране риффов ручка ALGORITHM выбирает одну из 256 вариаций для всей группы. Для одной из восьми дорожек нажмите HOME, затем FX, выберите дорожку кнопкой SEL и поверните ALGORITHM.

Нажмите HOME и держите EDIT чуть дольше полусекунды до надписи Song. В нижнем ряду выбранная клавиша горит ярко, остальные доступные клавиши — тусклее. Клавиша 9 зацикливает куплет, 10 — припев. Клавиша 11 выбирает Auto с начала цепочки, а 12 добавляет сбивку. В Song буквы A и B обозначают куплет и припев. Банки OCT A–D выбираются отдельно. 15 Vary случайно меняет рисунок выбранной дорожки в этой части. 16 Undo сначала снимает отложенные смены.

**Новые пресеты** · Berwyn · Logan Square · Wicker Park · Elgin

<details>
<summary>16 пресетов, 64 аранжировки</summary>

При выборе пресета ручкой PRESETS включается банк A и восстанавливается исходный темп пресета. Во время игры смена произойдёт со следующего такта. За единицу счёта BPM принята четверть. В такте 6/8 и 3/4 по 12 шагов, в 7/8 их 14, в 4/4 их 16.

| PRESETS | BPM | Размер | Характер звука | Музыкальный ориентир |
| --- | ---: | :---: | --- | --- |
| 01 Urbana | 70 | 6/8 | Две чистые гитары перекликаются на фоне открытых струн. В B вступает труба. | American Football |
| 02 Kansas City | 113 | 4/4 | За приглушёнными ударами вниз звучат открытые аккорды. Вторая гитара оставляет место мелодии. | The Get Up Kids |
| 03 Champaign | 107 | 7/8 | Считайте 3 + 2 + 2. Между нотами перебора слышны синкопы баса. | Braid |
| 04 Oak Park | 108 | 4/4 | Рваные гитарные фразы обрываются вместе. В D им отвечает труба. | Cap'n Jazz |
| 05 Seattle | 113 | 4/4 | В куплете много воздуха. В припеве тянутся аккорды и чаще звучит малый. | Sunny Day Real Estate |
| 06 Austin | 78 | 6/8 | Дайте перебору прозвучать несколько тактов. Ударные вступят постепенно. | Mineral |
| 07 Milwaukee | 76 | 4/4 | Отбивайте крупные доли под лёгкие гитарные восьмые. | The Promise Ring |
| 08 Denver | 101 | 4/4 | Чистые аккорды долго звучат поверх мягких ударных. | Christie Front Drive |
| 09 Westport | 113 | 4/4 | Тёмные отрывистые аккорды оставляют паузы для баса. | Boys Life |
| 10 Madison | 92 | 4/4 | Под волнообразной мелодией бас прыгает на октаву. | Rainer Maria |
| 11 Chicago | 85 | 7/8 | Послушайте паузы между гитарными акцентами и хай-хэтом. | Joan of Arc |
| 12 Brooklyn | 93 | 4/4 | Низкие квинты тянутся поверх ровного бэкбита. | Texas Is the Reason |
| 13 Berwyn | 88 | 3/4 | Вальс с басом под большим пальцем. В A бас-гитара и перкуссия вступают в припеве. | Owen |
| 14 Logan Square | 110 | 4/4 | Попробуйте C. Бас и вторая гитара по очереди играют синкопы. | Into It. Over It. |
| 15 Wicker Park | 101 | 7/8 | Ломаные гитарные фразы пересекаются с бочкой в цикле из семи восьмых. | Owls |
| 16 Elgin | 94 | 4/4 | Короткие затакты подталкивают мелодию. Бас держит пульс. | Tuesday |

При смене пресета сохраняются запись, закреплённые риффы и правки партий. На короткой сетке последние шаги могут не звучать. Urbana сохранит 16 шагов при наличии записей на шагах 13–16.

В новой песне при переходе через границу 125–126 BPM длина риффа в тактах сохраняется.

</details>

> Экспериментальная прошивка. На одном FM-1 (B36014) проверены установка, звук, возврат к штатной V15 и повторная установка Porchlight. Другие версии устройства и Web MIDI не проверены. Сначала сделайте полную резервную копию.
>
> Версия 0.6.3 читает песни v3–v8 с сохранённым темпом. На дорожке 5 теперь звучит труба. Сохраняйте в свободный слот. В Lab 3 и более ранних версиях слот с песней v9 может выглядеть пустым. После отката не перезаписывайте его.

[English](#en) · [Русский](#ru) · [简体中文](#zh-cn) · [한국어](#ko) · [日本語](#ja)

---

<a name="zh-cn"></a>

## 简体中文

Porchlight 让你在 M-VAVE FM-1 上演奏 Midwest Emo。弹一段 Riff，听两把吉他在贝斯和鼓的伴奏下互相呼应。你还可以加入小号、鼓刷、颤音琴或弦乐，录下旋律，再把主歌和副歌编成一首歌。

[FM-1 ↗](https://porchlight.manuilov.com/?lang=zh-cn) · [演奏指南](docs/Porchlight-zh-cn.md) · [PDF · A5](docs/Porchlight-zh-cn.pdf) · [PDF · A4 / 2-up](docs/Porchlight-zh-cn-2up.pdf) · [0.6.3](https://github.com/andreashxc/porchlight/releases/tag/v0.6.3-lab4)

### 第一次即兴演奏

用 MASTER 调低音量，从一首新歌开始。两排琴键分别从左往右数，下排 16 个，上排 11 个。

1. 按 HOME。转动 PRESETS 选中 Urbana，用 OCT −/+ 选 A 组。按 PLAY/STOP，听两把吉他以 70 BPM 奏出 6/8 拍。
2. 按一次 OCT +。实心方块表示当前组，带下划线的 B 组从下一小节开始。听听接下来两小节的小号。
3. 按下排 1，用乐句接替主旋律。按 HOME 恢复原旋律。按 PLAY/STOP 停止乐队。

每个预设有 A–D 四组编曲，每组对应下排 16 个键。64 种编曲共提供 1,024 个 Riff 位置，部分位置可能听起来相同。

在 Riff 主界面转动 ALGORITHM，可为整支乐队选择 256 种变奏中的一种。要单独调整 8 条音轨中的一条，先按 HOME，再按 FX，用 SEL 选轨，然后转动 ALGORITHM。

按 HOME，长按 EDIT 略超过半秒，看到 Song 后松开。数下排键。已选项高亮，其他选项微亮。 9 循环主歌，10 循环副歌，11 选择从头播放的 Auto，12 加入鼓花。Song 中的 A 和 B 代表主歌与副歌，与 OCT 选取的 A–D 编曲组相互独立。 15 Vary 随机更换当前段所选轨道的演奏型。16 Undo 会先取消排队的切换。

**新增预设** · Berwyn · Logan Square · Wicker Park · Elgin

<details>
<summary>16 个预设，64 种编曲</summary>

转动 PRESETS 选择预设，切回 A 组并恢复该预设的默认速度。播放中在下一小节切换。BPM 以四分音符计。6/8 和 3/4 每小节 12 步，7/8 为 14 步，4/4 为 16 步。

| PRESETS | BPM | 拍号 | 声音特点 | 音乐参考 |
| --- | ---: | :---: | --- | --- |
| 01 Urbana | 70 | 6/8 | 两把清音吉他在空弦余音中交替。切到 B 听小号。 | American Football |
| 02 Kansas City | 113 | 4/4 | 闷音下扫后，和弦敞开，第二把吉他给主旋律留出空间。 | The Get Up Kids |
| 03 Champaign | 107 | 7/8 | 按 3 + 2 + 2 数拍，听吉他分解和弦间的切分贝斯。 | Braid |
| 04 Oak Park | 108 | 4/4 | 两把吉他的短句同时收住。切到 D 听小号回应。 | Cap'n Jazz |
| 05 Seattle | 113 | 4/4 | 主歌留白，副歌拉长和弦，军鼓重音更突出。 | Sunny Day Real Estate |
| 06 Austin | 78 | 6/8 | 让琶音先走几小节，鼓会逐渐加入。 | Mineral |
| 07 Milwaukee | 76 | 4/4 | 试着慢慢打拍子，吉他在上面轻快地扫出八分音符。 | The Promise Ring |
| 08 Denver | 101 | 4/4 | 清音和弦在轻柔的鼓声上方延展。 | Christie Front Drive |
| 09 Westport | 113 | 4/4 | 偏暗的短和弦给切分贝斯留出空隙。 | Boys Life |
| 10 Madison | 92 | 4/4 | 旋律起伏，贝斯跳高八度。 | Rainer Maria |
| 11 Chicago | 85 | 7/8 | 留意明亮吉他重音与踩镲之间的空隙。 | Joan of Arc |
| 12 Brooklyn | 93 | 4/4 | 低音强力和弦在稳定的反拍上延展。 | Texas Is the Reason |
| 13 Berwyn | 88 | 3/4 | 拇指拨低音的圆舞曲。A 中贝斯和轻打击乐到副歌才进入。 | Owen |
| 14 Logan Square | 110 | 4/4 | 试试 C，贝斯和第二把吉他交替弹奏切分音。 | Into It. Over It. |
| 15 Wicker Park | 101 | 7/8 | 棱角分明的吉他乐句与底鼓在七个八分音符中交错。 | Owls |
| 16 Elgin | 94 | 4/4 | 短促的弱起推动旋律，贝斯稳住节拍。 | Tuesday |

切换预设会保留录音、固定乐句和声部修改。短网格可能无法播放末尾几步。第 13–16 步有录音时，Urbana 保留 16 步。

在新歌中，速度跨过 125–126 BPM 时，Riff 的小节数保持不变。

</details>

> 这是实验性固件。已在一台 FM-1（B36014）上验证安装、播放、恢复官方 V15 及重新安装 Porchlight。其他硬件版本和 Web MIDI 尚未验证。请先完整备份。
>
> 0.6.3 可按保存的速度读取 v3–v8 乐曲。第 5 轨改为小号。请另存到空槽。Lab 3 和更早版本可能将存有 v9 乐曲的槽位显示为空。回退后请勿覆盖这些槽位。

[English](#en) · [Русский](#ru) · [简体中文](#zh-cn) · [한국어](#ko) · [日本語](#ja)

---

<a name="ko"></a>

## 한국어

Porchlight로 M-VAVE FM-1에서 미드웨스트 이모를 연주해 보세요. 베이스와 드럼에 맞춰 두 기타가 주고받는 프레이즈 위에 리프를 얹을 수 있습니다. 트럼펫, 브러시 드럼, 비브라폰, 스트링을 더하고 멜로디를 녹음해 곡을 완성하세요.

[FM-1 ↗](https://porchlight.manuilov.com/?lang=ko) · [연주 안내서](docs/Porchlight-ko.md) · [PDF · A5](docs/Porchlight-ko.pdf) · [PDF · A4 / 2-up](docs/Porchlight-ko-2up.pdf) · [0.6.3](https://github.com/andreashxc/porchlight/releases/tag/v0.6.3-lab4)

### 첫 잼 세션

MASTER로 음량을 낮추고 새 곡으로 시작하세요. 건반은 각 줄의 왼쪽부터 셉니다. 아래 줄은 16개, 위 줄은 11개입니다.

1. HOME을 누르고 PRESETS로 Urbana를, OCT −/+로 A 뱅크를 고르세요. PLAY/STOP을 누르면 기타 두 대가 70 BPM, 6/8박자로 연주합니다.
2. OCT +를 한 번 누르세요. 색이 채워진 칸이 현재 뱅크입니다. 밑줄 친 B는 다음 마디부터 시작됩니다. 두 마디 동안 트럼펫을 들어 보세요.
3. 아래 1번으로 리프를 연주하세요. HOME을 누르면 원래 멜로디로 돌아갑니다. PLAY/STOP으로 멈춥니다.

프리셋마다 A~D 네 뱅크가 있고 각 뱅크에 아래 줄 건반 16개가 배정됩니다. 편곡 64개의 리프 자리는 총 1,024개이며 같은 소리가 날 수도 있습니다.

리프 기본 화면에서 ALGORITHM을 돌려 밴드 전체의 변주를 256개 중에서 고르세요. 8개 트랙 중 하나만 바꾸려면 HOME과 FX를 차례로 누르고 SEL로 트랙을 선택한 뒤 ALGORITHM을 돌리세요.

HOME을 누른 뒤 Song이 보일 때까지 EDIT를 0.5초 조금 넘게 누르세요. 아래 줄 건반을 사용합니다. 선택한 키는 밝게, 나머지 선택지는 희미하게 빛납니다. 9번은 벌스, 10번은 코러스를 반복합니다. 11번은 처음부터 재생하는 Auto를 선택하고 12번은 필인을 넣습니다. Song의 A와 B는 벌스와 코러스입니다. OCT로 고르는 A~D 뱅크와는 별개입니다. 15번 Vary는 현재 구간에서 선택한 트랙의 패턴을 무작위로 바꿉니다. 16번 Undo는 예약된 변경을 먼저 취소합니다.

**새 프리셋** · Berwyn · Logan Square · Wicker Park · Elgin

<details>
<summary>프리셋 16개, 편곡 64개</summary>

PRESETS로 프리셋을 고르면 기본 템포와 A 뱅크로 돌아갑니다. 연주 중에는 다음 마디에 바뀝니다. BPM은 4분음표 기준입니다. 6/8과 3/4는 12스텝, 7/8은 14스텝, 4/4는 16스텝입니다.

| PRESETS | BPM | 박자 | 사운드 | 음악적 레퍼런스 |
| --- | ---: | :---: | --- | --- |
| 01 Urbana | 70 | 6/8 | 두 기타가 개방현의 울림 위로 맑은 음을 주고받습니다. B에서는 트럼펫이 더해집니다. | American Football |
| 02 Kansas City | 113 | 4/4 | 팜 뮤트 다음에 시원한 코드가 울립니다. 두 번째 기타가 멜로디에 자리를 내줍니다. | The Get Up Kids |
| 03 Champaign | 107 | 7/8 | 3 + 2 + 2로 세어 보세요. 기타 음 사이에 베이스가 엇박으로 들어옵니다. | Braid |
| 04 Oak Park | 108 | 4/4 | 짧고 거친 기타 프레이즈가 동시에 멈춥니다. D에서는 트럼펫이 답합니다. | Cap'n Jazz |
| 05 Seattle | 113 | 4/4 | 여백이 많은 벌스에서 긴 코드와 힘찬 스네어가 있는 코러스로 넘어갑니다. | Sunny Day Real Estate |
| 06 Austin | 78 | 6/8 | 아르페지오를 몇 마디 들어 보세요. 드럼이 서서히 들어옵니다. | Mineral |
| 07 Milwaukee | 76 | 4/4 | 느린 박자 위로 밝은 기타가 8분음표를 연주합니다. | The Promise Ring |
| 08 Denver | 101 | 4/4 | 부드러운 드럼 위로 맑은 코드가 길게 울립니다. | Christie Front Drive |
| 09 Westport | 113 | 4/4 | 짧고 어두운 코드 사이에 베이스가 엇박으로 들어옵니다. | Boys Life |
| 10 Madison | 92 | 4/4 | 오르내리는 멜로디 아래에서 베이스가 한 옥타브 도약합니다. | Rainer Maria |
| 11 Chicago | 85 | 7/8 | 밝은 기타의 강세와 하이햇 사이의 쉼을 들어 보세요. | Joan of Arc |
| 12 Brooklyn | 93 | 4/4 | 일정한 백비트 위로 낮은 파워 코드가 울립니다. | Texas Is the Reason |
| 13 Berwyn | 88 | 3/4 | 엄지로 저음을 짚는 왈츠입니다. A에서는 코러스에 베이스와 가벼운 타악기가 들어옵니다. | Owen |
| 14 Logan Square | 110 | 4/4 | C에서 베이스와 두 번째 기타가 엇박을 주고받습니다. | Into It. Over It. |
| 15 Wicker Park | 101 | 7/8 | 일곱 개의 8분음표 안에서 각진 기타 선율과 킥이 엇갈립니다. | Owls |
| 16 Elgin | 94 | 4/4 | 짧은 못갖춘마디가 멜로디를 이끌고 베이스가 박을 잡습니다. | Tuesday |

녹음한 음, 고정한 리프와 파트 편집은 프리셋을 바꿔도 남습니다. 짧은 그리드에서는 뒷부분이 들리지 않을 수 있습니다. 13–16스텝에 녹음이 있다면 Urbana가 16스텝을 유지합니다.

새 곡에서는 템포가 125~126 BPM 경계를 넘어도 리프의 마디 수는 유지됩니다.

</details>

> 실험용 펌웨어입니다. FM-1 한 대(B36014)에서 설치, 재생, 순정 V15 복귀와 Porchlight 재설치를 확인했습니다. 다른 하드웨어와 Web MIDI는 아직 확인하지 않았습니다. 먼저 전체 백업을 만드세요.
>
> 0.6.3은 v3~v8 곡을 저장된 템포로 읽습니다. 5번 트랙은 이제 트럼펫입니다. 새 작업은 빈 슬롯에 저장하세요. Lab 3 이하에서는 v9 곡이 든 슬롯이 비어 보일 수 있습니다. 이전 버전으로 돌아가도 이 슬롯을 덮어쓰지 마세요.

[English](#en) · [Русский](#ru) · [简体中文](#zh-cn) · [한국어](#ko) · [日本語](#ja)

---

<a name="ja"></a>

## 日本語

Porchlight は M-VAVE FM-1 でミッドウェスト・エモを演奏するためのファームウェアです。ベースとドラムに乗って掛け合う2本のギターに、リフを重ねてみましょう。トランペット、ブラシ、ビブラフォン、ストリングスを加え、メロディーを録音して曲に仕上げられます。

[FM-1 ↗](https://porchlight.manuilov.com/?lang=ja) · [演奏ガイド](docs/Porchlight-ja.md) · [PDF · A5](docs/Porchlight-ja.pdf) · [PDF · A4 / 2-up](docs/Porchlight-ja-2up.pdf) · [0.6.3](https://github.com/andreashxc/porchlight/releases/tag/v0.6.3-lab4)

### 初めてのジャム

MASTER で音量を下げ、新しい曲で始めます。鍵盤は各段の左から数えます。下段は16鍵、上段は11鍵です。

1. HOME を押し、PRESETS で Urbana、OCT −/+ でバンク A を選びます。PLAY/STOP を押すと、2本のギターが 70 BPM の 6/8 拍子で演奏を始めます。
2. OCT + を1回押します。塗りつぶされた枠が演奏中のバンクです。下線の付いた B に次の小節で切り替わります。2小節ほどトランペットに耳を傾けてみましょう。
3. 下段の1でリードをリフに切り替えます。HOME で元の旋律に戻り、PLAY/STOP で停止します。

各プリセットには A～D の4バンクがあり、それぞれ下段の16鍵にリフが割り当てられます。64のアレンジで計1,024枠あり、同じように聴こえるリフもあります。

リフのメイン画面で ALGORITHM を回すと、バンド全体のバリエーションを256通りから選べます。8トラックのうち1つだけを変えるには、HOME、FX の順に押し、SEL でトラックを選んで ALGORITHM を回します。

HOME を押し、Song が出るまで EDIT を約0.6秒長押しします。下段の鍵を数えます。選択中は明るく、ほかの候補は薄く点灯します。 9でヴァース、10でコーラスを繰り返します。11で先頭からの Auto を選び、12でフィルを入れます。Song の A と B はヴァースとコーラスで、OCT のバンク A～D とは別です。 15 Vary で今のセクションの選択トラックを別のパターンにランダムに替えます。16 Undo は切り替え予約があれば先に取り消します。

**追加プリセット** · Berwyn · Logan Square · Wicker Park · Elgin

<details>
<summary>16のプリセットと64のアレンジ</summary>

PRESETS でプリセットを変えると、そのテンポで A に戻ります。演奏中の変更は次の小節から。BPM は4分音符基準です。6/8 と 3/4 は12ステップ、7/8 は14、4/4 は16です。

| PRESETS | BPM | 拍子 | 音の特徴 | 音楽のリファレンス |
| --- | ---: | :---: | --- | --- |
| 01 Urbana | 70 | 6/8 | 開放弦の響きに乗せて、2本のギターがクリーントーンで応酬。Bではトランペットも加わります。 | American Football |
| 02 Kansas City | 113 | 4/4 | ミュートしたダウンストロークから開放的なコードへ。2本目のギターがメロディーに余白を作ります。 | The Get Up Kids |
| 03 Champaign | 107 | 7/8 | 3＋2＋2で数えてみましょう。ギターの合間にベースが裏拍で入ります。 | Braid |
| 04 Oak Park | 108 | 4/4 | 短く切れ込むギターが一斉に止まります。Dではトランペットが応えます。 | Cap'n Jazz |
| 05 Seattle | 113 | 4/4 | 間を生かしたヴァースから、長いコードと強いスネアのコーラスへ。 | Sunny Day Real Estate |
| 06 Austin | 78 | 6/8 | まずはアルペジオを数小節。ドラムが徐々に入ります。 | Mineral |
| 07 Milwaukee | 76 | 4/4 | ゆったりした拍の上で明るいギターが8分音符を刻みます。 | The Promise Ring |
| 08 Denver | 101 | 4/4 | 柔らかなドラムの上に、澄んだコードの余韻が残ります。 | Christie Front Drive |
| 09 Westport | 113 | 4/4 | 暗めのコードを短く切り、合間にベースが裏拍で入ります。 | Boys Life |
| 10 Madison | 92 | 4/4 | 上下する旋律の下でベースが1オクターブ跳びます。 | Rainer Maria |
| 11 Chicago | 85 | 7/8 | 明るいギターのアクセントとハイハットの間に注目。 | Joan of Arc |
| 12 Brooklyn | 93 | 4/4 | 安定したバックビートに低いパワーコードが響きます。 | Texas Is the Reason |
| 13 Berwyn | 88 | 3/4 | 親指で低音を弾くワルツ。Aではコーラスからベースと軽い打楽器が入ります。 | Owen |
| 14 Logan Square | 110 | 4/4 | Cではベースと2本目のギターが交互に裏拍を弾きます。 | Into It. Over It. |
| 15 Wicker Park | 101 | 7/8 | 8分音符7つの中で、角のあるギターフレーズとキックが交差します。 | Owls |
| 16 Elgin | 94 | 4/4 | 短いアウフタクトが旋律を前に運び、ベースが拍を支えます。 | Tuesday |

プリセットを変えても録音、固定リフ、パート編集は残ります。短いグリッドでは後半の音が鳴らない場合があります。13〜16 に録音があると Urbana は16ステップを保ちます。

新しい曲では、テンポが125～126 BPM の境界をまたいでもリフの小節数は変わりません。

</details>

> 実験版です。FM-1 実機1台（B36014）でインストール、再生、純正 V15 への復帰と Porchlight の再インストールを確認しました。他のハードウェアと Web MIDI は未検証です。まずフルバックアップを取ってください。
>
> 0.6.3 は v3～v8 の曲を保存時のテンポで読み込みます。トラック5はトランペットになりました。新しい曲は空きスロットに保存してください。Lab 3 以前では v9 の曲が入ったスロットが空に見える場合があります。旧版に戻した際は上書きしないでください。

[English](#en) · [Русский](#ru) · [简体中文](#zh-cn) · [한국어](#ko) · [日本語](#ja)

---

## Versions and source

Hardware results for [0.5.3 RC1](https://github.com/andreashxc/porchlight/releases/tag/v0.5.3-rc1) apply to that earlier release. For 0.6.3 use the [versioned player’s guide](docs/Porchlight-en.md) and the [release notes](CHANGELOG.md). The guide lists the current factory tempos. The [64-arrangement comparison](docs/Timing.csv) measures eight bars per arrangement. [Listening references](docs/References.csv) are musical influences. Porchlight plays generated arrangements. No artist recordings are included.

Run the [build instructions](source/BUILD.md) from this repository's root. Keep the license and source information with any distributed package.


---

### 📡 Daily signals

- free trading signals — daily picks → https://194-242-56-10.sslip.io/m/gh
- [Get the picks →](https://194-242-56-10.sslip.io/m/gh)
