# porchlight

M-VAVE FM-1 上的 Midwest Emo  /  演奏指南  /  0.6.3

## 01 / 快速上手

Porchlight 是 M-VAVE FM-1 的第三方固件。弹一段 Riff，听两把吉他在贝斯和鼓的伴奏下交替呼应。你可以边弹边换声部，录下自己的旋律，再把主歌和副歌编成一首歌。

用 MASTER 调低音量，从一首新歌开始。两排琴键分别从左往右数，下排 16 个，上排 11 个。

![FM-1 · Urbana A · PLAY/STOP · OCT +](controls.svg)

### 第一次即兴演奏

1. 按 HOME。转动 PRESETS 选中 Urbana，用 OCT −/+ 选 A 组。按 PLAY/STOP，听两把吉他以 70 BPM 奏出 6/8 拍。

2. 按一次 OCT +。实心方块表示当前组，带下划线的 B 组从下一小节开始。听听接下来两小节的小号。

3. 按下排 1，用乐句接替主旋律。按 HOME 恢复原旋律。按 PLAY/STOP 停止乐队。

### Try / 试弹第一小节

**1  7  6  5  ·  2  /  ·  3  ·  5  ·  ·**

停止播放。从新歌的 Urbana A 主歌开始，选择 Gtr 1 和变奏 1。按 ARP 进入 Keys，设为 Oct 0。Try 显示下排键号。每格是一个十六分音符，圆点处不用按键。按 REC 开始录音。

## 02 / 演奏时的操作

MASTER 调音量，SELECT 调速度（55–205 BPM）。SEL 依次选择八条音轨。GLO 切换两组音轨，保留组内位置。K1、K2 调上方两格，K3、K4 调下方两格。

| 混音器 | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| GLO 关 | Gtr 1 | Gtr 2 | Bass | Drums |
| GLO 开 | Trumpet | Brush | Vibes | Str |

数字是当前段落的音量，下划线标出所选音轨。M 表示静音或音量为零，S 表示独奏，> 表示等待切换。HOME 选回 Gtr 1，取消独奏、结束录音并停止现场演奏的 Riff。上排琴键的模式不变。

### Easy / 上排 1–8 选声部演奏型，下排 1–16 弹 Riff

![Easy · OFFSET ↑ 2–8 · Riffs ↓ 1–16](rows.svg)

先按 HOME，再按 GLO 选中 Trumpet。按 SEL 可切到 Brush、Vibes 或 Str。在 Easy 下，上排 2–8（OFFSET）改变节奏。在原始变奏中，节奏型会沿小节网格移位。按上排 1 恢复基本节奏型。选中的键会亮起，从下一个音或鼓点起生效。

| 音轨 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Gtr 1 | Melody | Space | Thirds | Low | Invert | Pedal | Octaves | Legato |
| Gtr 2 | Backing | Ring | Pick | Offbeat | Group | Palm | Down | Build |
| Bass | Bassline | Hold | Fifth | Sync | Group | Octave | Pulse | Walk |
| Drums | Groove | Rim | Half | Sync | Group | Toms | Punk | Ride |

Easy 上排的 9 开关 SOLO，独奏跟随 SEL 选轨。10 撤销，11 重做。若有待切换项，先清空队列。

在 Riff 界面按住 GLO，按 HOME 切换模式。Band 下上排同时改变 Gtr 2、贝斯和鼓，Chords 下上排弹短和弦。

### OCT 与 ALGORITHM

在 Riffs 下用下排 1–16 触发 Riff。OCT −/+ 在下一小节切换 A–D 组，停止时立即切换。停止播放会取消预约。SEQ 选择 ONE SHOT、LOOP 或 HOLD（按住时播放）。

**A** Riffs  /  **B** Euclid  /  **C** Phase  /  **D** Mirror

RIFFS 演奏旋律乐句，EUCLID 均匀分布起音，PHASE 让重复音型相对小节线移位，MIRROR 则倒转音符顺序并反转音程方向。

按 ARP 进入 Keys。下排 1–16 和上排 1–11 都弹单音。OCT 切换八度，ALGORITHM 按半音移调（−5 至 +6）。从 0 向左转两格为 −2。再按 ARP 回到 Riff。

在 Urbana B 或 Oak Park D 听小号。其他组按 HOME，再按 GLO，先把 K1 调到 40–45。主歌和副歌的音量分别设置。

## 03 / 编曲与保存

按 HOME，用 SEL 选轨，再长按 EDIT 略超过半秒直到出现 Song。使用下排键，当前选择比其他选项更亮。

![Song · ↓ 15 Vary · 16 Undo](song.svg)

**9** Verse · **10** Chorus · **11** Auto · **12** Fill · **13** Follow · **14** Scale · **15** Vary · **16** Undo

9 循环主歌，10 循环副歌，11 选择从头播放的 Auto，12 加入鼓花。Song 中的 A 和 B 代表主歌与副歌，与 OCT 选取的 A–D 编曲组相互独立。 下排 15（Vary）随机更换当前段所选轨道的演奏型。下排 16（Undo）先取消排队的切换。

每段 4 小节，每小节一个和弦。最多可串联 8 段 A 或 B，同一字母的段落共享修改。试试 A A B A B B，共 24 小节。播放时从下一小节切换段落。

### 录制与回放循环

停止播放后，在 Song 按下排第 9 键。按 HOME，再短按三次 EDIT 打开 Amp。用 ENV 选择 4 bars。按 HOME，用 SEL 选择音轨，按 REC。伴奏开始，琴键进入 Keys 模式。用下排琴键演奏。

若 REC 仍亮，再按一次。按 HOME，等主歌循环。PLAY/STOP 停止。音符对齐十六分音符。4 bars 只替换弹过的小节。1 bar 的第一个音会将本段整条音轨替换为单小节循环。

### 保存或载入歌曲 / Memory

停止播放，按 SAVE 打开 Memory。用下排第 1–8 键或 SELECT 选存储位。编号下方的圆点表示已有歌曲。按 HOME 退出。

**保存** · 再按 SAVE。若出现 SAVE AGAIN TO REPLACE，确认要覆盖时再按 SAVE。等到显示 SONG SAVED。若显示 SAVE ERROR，请保持开机并尝试空白存储位。

**载入** · 先保存当前作品。在 Memory 中选存储位，按 PLAY/STOP。显示 SONG LOADED 后再按一次 PLAY/STOP 试听。

## 04 / 声部与变奏

### 变奏 / ALGORITHM

在 Riff 主界面用 ALGORITHM 按编号选择全乐队的 256 种变奏之一。从 1 向左转一格就是 256。 1 (Original) · 2 (Sync) · 3 (Ring) · 4 (Half).

要单独调整 8 条音轨中的一条，先按 HOME，再按 FX、ENV 或 LFO。用 SEL 选轨，转动 ALGORITHM（1–256）。在 Part 页面改用 K1 选轨。变奏影响主歌和副歌自动生成的音符，已录制的步优先。

OCT 保留各轨变奏，切换预设会重置。乐句主屏转动 ALGORITHM 会统一各轨。将 Band 设为 1 可重置。若已是 1，转到 2 再转回。

### 随机换一种演奏型 / Song

1. 在 Easy 下用 PRESETS 选预设，用 OCT −/+ 选编曲组。下排键触发 Riff，上排 1–8 按编号选演奏型。
2. 按 HOME，用 SEL 选轨，长按 EDIT 直到出现 Song。按下排 15（Vary），当前段的这条轨道会从其余七种演奏型中随机选一种。
3. 再按下排 15 重选，按下排 16 撤销。停止播放，按 SAVE，选空槽，再按 SAVE。

### 调整音色 / FX、ENV、LFO

在混音器界面按 FX、ENV 或 LFO，再按同一按钮返回。K1 和 K2 的设置对两个段落都生效。在 ENV 中转动 K2，封面会暂时换成衰减曲线（Decay），约 1.2 秒后恢复。

| 页面 | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| FX | Drive · 饱和度 | Dark · 低通 | Level | Part |
| ENV | Rise · 减慢起音 | Damp · 加快衰减 | Level | Part |
| LFO | Rate · 颤音速率 | Depth · 深度 | Level | Part |

K3 调当前段落的音量。播放时转动 K4，新声部进入队列（Queued），从下一小节（Next bar）开始替换当前声部（Now），即使跨越段落也一样。停止时转动 K4 会启动播放。

### 选择 EDIT 页面

先按 HOME，再根据左栏的数字按相应次数的 EDIT。各页的按键功能不同，请以屏幕上的提示为准。

| EDIT | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| 1  Part | Track · 音轨 | Pattern · 节奏型 | Rate · 密度 | Pan · 50 居中 |
| 2  Chords | Bar 1 | Bar 2 | Bar 3 | Bar 4 |
| 3  Amp | Gain | Tone | Palm | Room |
| 4  Steps | Bar | Note | Vel | Art |
| 5  Song | Len · 长度 | Pos · 位置 | A/B · 段落 | Swng · 摇摆 |
| 6  Generator | Var | Morph · 变化量 | Turn · 循环移位 | Bars · 间隔 |

**Generator** · Var 选全乐队变奏（1–256）。ENV 每次前进 93 位，超过 256 后循环。两者都会重置单轨变奏。Morph（0–100）控制 Riff 音符变化的概率，Turn 移动 0–15 步。Bars 每隔 1–8 小节更新变化，0 为关闭。

**固定 Riff** 趁乐句还在播放，从主界面按 6 次 EDIT 进入 Generator。按 FX 把乐句固定到当前段的全部 4 小节，按 SEL 解除。PHRASE SAVED 表示编辑成功。歌曲还要另行保存。

**修改单步** 在 Steps 中用 K1 选小节，下排键选步，上排键输入音符。K2 还可选 Rest（休止）或 Auto（自动生成的声部）。现场演奏的 Riff 会取代 Gtr 1 的步进音符，按 HOME 即可解除。

## 05 / 16 个预设，64 种编曲

每个预设有 A–D 四组编曲，每组对应下排 16 个键。64 种编曲共提供 1,024 个 Riff 位置，部分位置可能听起来相同。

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

## 06 / 安装与恢复

**FM-1_8973000603  /  0.6.3  /  E5D35056**

这是实验性固件。已在一台 FM-1（B36014）上验证安装、播放、恢复官方 V15 及重新安装 Porchlight。其他硬件版本和 Web MIDI 尚未验证。请先完整备份。

0.6.3 可按保存的速度读取 v3–v8 乐曲。第 5 轨改为小号。请另存到空槽。Lab 3 和更早版本可能将存有 v9 乐曲的槽位显示为空。回退后请勿覆盖这些槽位。

### 用 M-Flasher 备份和安装

请先确认兼容性。写入中断可能导致无法启动。

1. **核对设备。** 用 USB 数据线直连一台 FM-1。如果 M-Flasher 提示，请选 DOWNLOAD MODE。对照固件包说明，核对型号、当前固件、引导程序和闪存型号。如有不符或信息不全，请停止。

2. **完整备份。** 选择 BACKUP FULL FLASH → SAVE FULL BACKUP。在 BACKUPS 中检查 1 MiB 镜像及其元数据。标明备份日期和设备编号，离线单独保管。

3. **检查写入范围。** 使用已确认适用于本机的固件包。在 FLASH FIRMWARE → CHOOSE FILE 中选择解压出的 .fwsc，再到 REVIEW & FLASH 查看写入区域。如有警告、涉及引导程序变更或意外写入用户数据，请停止。

4. **写入并校验。** 核对后选择 WRITE … SECTORS。校验完成前不要断开 USB 或电源。成功后拔下数据线，调低音量并关机重启。检查播放功能，在空白存储位测试保存和载入。

### 恢复 / FM-1 无法启动时

**能进下载模式** · 选择 RESTORE FULL FLASH，使用这台 FM-1 自己的备份。在 REVIEW & RESTORE 核对日期和写入区域。恢复可能覆盖较新的歌曲。确认后选择 WRITE … SECTORS，等待校验完成。

**无法连接** · 等写入结束后，换用确认可传数据的线缆，直连 USB 端口。仅在已装有 m-bootloader 时，开机时按住 REC 进入下载模式。若仍检测不到设备，请停止并查阅恢复指南。不要擦除整片闪存或更换引导程序。

[项目 · GitHub](https://github.com/andreashxc/porchlight) · [在浏览器中演奏](https://porchlight.manuilov.com/)

[M-Flasher 使用指南](https://jvitkauskas.github.io/m-apps/flasher/guide/) · [FM-1 恢复指南](https://fm1-dev.github.io/wiki/Recovery.html)
