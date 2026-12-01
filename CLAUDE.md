# CAVERN AMBUSH

笠井のカッパ杯ウィンター（GFFコンテスト）応募作品。
砂に潜るバウンティハンターが洞窟の賊のアジトを制圧する、ステルス3Dシューティング。

## 参考資料
- 企画書: `08_笠井友斗_企画書_CAVERN_AMBUSH.pptx`
- タスク表（Notion）: https://app.notion.com/p/3fbdbc3807ce80f29a89ca25d3b94d1c
  - α版: 〜11/16（ステージ1で通しで遊べる。BGM・SE・エフェクトもα版に入れる）、β版: 11/17〜12/27（盾持ち兵・ステージ2・ボス部屋・隊長・ボス＋素材・UI・演出・グレネード周りの音とエフェクト）、提出準備: 12/28〜12/30

## 目標（成績）
- Aランクを狙う
  - B: 動き回って撃って倒す／挙動の違う敵が3種類以上（同じ挙動は1種類とみなす）／アウトゲーム（タイトル・リザルト・クリア画面）があり、ゲームループする
  - A: Bに加えて、アウトゲームに動きをつける（画像を貼るだけにしない）＋プレイヤーの動作にエフェクトと音をつける

## ゲーム仕様の要点
- 浮上中: 一人称（画面には銃のみ）。短射程の砂弾を撃つ
- 潜行中: 三人称。撃てないが敵の弾も当たらない。地中でリロード。敵に近づくと感知される
  - 敵に見つかるかどうかは、切り替えの途中は切り替える前の状態として扱う（浮上しきるまでは見つからない。潜りきるまでは見つかる。`Player::IsUnderground`）
  - 切り替え中（プレイヤーが動けない間）は、敵（`EnemyBase::Update`）・敵の弾（`EnemyBullet::Update`）・クリアタイムを止める（`Player::IsWorldPaused`）。砂しぶき・砂ぼこりなどのエフェクトは止めない
  - 弾は、潜るボタンを押して動けなくなった瞬間から、浮上しきるまで当たらない（潜っている間と切り替え中は無敵。`Player::Damage`・`HitTest`）
  - 床（砂）は基本的にどこでも潜れる。オブジェクト（岩・木箱など）の上は潜れない
- プレイヤーの操作は 移動・視点 に加えて「潜行／浮上」「リーン」「リロード」「射撃」のみ。空は飛べない
  - リロードは潜行中だけボタンで行える（浮上中は不可）。1発ずつ補充され、浮上すると中断（入った分は残る）
  - ボタン: 潜行／浮上 B、射撃 RB2、スコープをのぞく LB2（押している間。ズーム1.5倍・視点と移動が遅くなる）、リロード X、リーン LB1／RB1
- ステージ1 → ステージ2（隊長がカギを落とす）→ ボス部屋（ジェットパックで浮遊するボス）
  - ステージ1とステージ2は、門の横から入る潜ったときだけ通れる抜け道でつながっていて、兵士を倒さなくても行き来できる（ステージ2からも同じ道で戻れる）。抜け道は途中で3つに分かれ、正解の1本だけがステージ2に続く（ほかは行き止まり）
  - ボス部屋に入るには、ステージ1・2の兵士を全員倒し、さらに隊長のカギを持っている必要がある
  - ステージ1の正解の抜け道の奥（`StageExit`）に潜って着くとステージ2へ。ステージ2の奥の扉（`BossDoor`）に浮上して近づくとボス部屋へ（ステージ1・2の兵士が全滅していて、隊長のカギを持っているときだけ。足りないときは画面にメッセージ）。ステージ2の戻る抜け道の出口（`StageBack`）に潜って着くとステージ1へ戻り、ステージ1の `StageExit` の位置に潜ったまま出る（着いてすぐ戻らないよう、出口から300離れるまでは反応しない）
  - ステージ2は、ステージ1から来た抜け道（戻る道）の中で潜ったまま始まり、そこから出てきて攻略を始める（tkl の Point `PlayerStartDive`、`Player::SetStartDiving`）
  - ステージ2: 賊の本拠地の奥。大きな広間＋周りの部屋（入口・兵舎・倉庫・北東の部屋・隊長の部屋）、部屋どうしをつなぐ潜ったときだけ通れる抜け道が2本
  - ボス部屋は別のマップ（`BossRoom.tkl`）。扉を通ると暗転してムービーを流し、その間に読み込む（ムービーはまだ）。ボス部屋で倒れたらリトライはできず、タイトルへ戻るだけ（`GameFlow::CanRetry`）
  - リトライは倒れたステージの最初から（ステージ1には戻らない）。合計タイムには倒れるまでの時間も足す（`GameFlow::AddPlayTime`）
  - 隊長: 雑魚兵の基本の動きに加えて、グレネードと物陰からのリーン撃ちを使う（雑魚兵と別種類として数えるため）
  - 倒した兵士はステージを移っても生き返らない（`GameFlow` がステージごとに覚える。リトライすると、そのステージに入ったときの状態とカギの有無に戻る）。兵士の配置は `Game.cpp` の `STAGE1_SOLDIERS`・`STAGE2_SOLDIERS`（ワールド座標と種類）。隊長を倒すとカギ（`KeyItem`）を落とし、近づくと拾う
  - 雑魚兵はグレネードを使わない
  - ボス: 基本ずっと空中に浮いてライフルで撃つ。たまにグレネードを連続で投げる。プレイヤーはそれまでと同じくオブジェクトに隠れ、潜行も使いながら下から撃つ
  - ボス部屋での1対1では、前半はジェットパックで空中から攻撃し、HPが半分になるとジェットパックが不調・故障するムービーを入れて、そこから地上戦にする（ステージ1に仮置きしている間は入れない）
  - ボスの大きさは雑魚兵より一回り大きい（`Boss.cpp` の `MODEL_SCALE` 1.25）
- 敵: 雑魚兵 / 盾持ち兵（正面からの弾を無効化）/ 隊長 / ボス（賊のボス。賞金首ではない）
  - 敵は4種類とも入れる（3種類以上がBランクの条件）
- HPが0でゲームオーバー、ボス撃破でクリア

## 作業ルール
- 新規ファイルは UTF-8（BOM付き）・改行CRLF で作る（シェーダー `.fx` だけは BOM を付けない。BOM があるとシェーダーのコンパイルが通らない）
- 笠井への返答・説明は必ず日本語で書く
- ゲームを起動したり画面を撮ったりしない（笠井がPCを使っている。プレイ確認は笠井が行い、スクリーンショットをくれる）
- 進捗報告の pptx（`08_*_進捗報告*.pptx`）はリポジトリに入れない。購入素材の元データも入れない（再配布しない）
- コードに注釈コメントは基本書かない
- 操作はコントローラーのみ（g_pad）。キーボード・マウスは使わない
- コードを書いたら、何を実装したか・作った関数と役割を簡潔に説明する
- コードを書いたら Debug|x64 でビルドしてエラーがないことを確認してから渡す
- プレイ確認は笠井が行う。素材探しは Claude が行ってもよいが、使う前（ダウンロードする前）に配布元・ライセンス・ファイルを笠井に見せて確認をもらう。アニメーションの実装は任されることがある
- Notion のタスクは、笠井の「OK」が出てからステータスを「完了」にする
- Notion の子タスクは 1日3コマ（午前 9:00〜12:00／午後 13:00〜17:00／夜 19:00〜22:00）で時刻付きの期日を入れる。作業2日ごとに何も入れない予備日を1日置く（10/25 から3日おき）。タスクが予備日をまたがないように組む
- Notion の親タスク（サブアイテムを持つタスク）の期日は「最後のサブアイテムの終了日 + 1日」にする
- Notion のタスク名は「（主語：）何を・どうする」＋「〜の実装／〜の機能追加／〜の制作／〜の組み込み」で書き、ページ内に「やること」「完了の目安」を書く
- コミット: タスクにOKが出たとき、または指示があったとき（日本語のメッセージ）
- Push: 指示があったとき、または一日の作業が終わるとき
- 一日の作業が終わったら、下の「作業ログ」にその日やったことを追記し、不要になったメモリを掃除してから Push する
- 新しいチャットでは、まずこのファイル全体と、作業ログの最新の日の「次回」「未決定」「保留」を読んでから始める。見た目や演出は何度も試して戻すことが多いので、試して外した案（作業ログや各節に書いてある）を繰り返さない

## 環境
- エンジン: k2Engine（C++ / DirectX12）。`k2Engine/` と `k2EngineLow/` はエンジン本体
- ゲームのコード: `Game/`。新しいファイルは `Game.vcxproj` と `.filters` に追加する
- モデルなどの素材: `Game/Assets/`（モデルは `modelData/`、.tkm / .tks / .tka）
- ビルド: `C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\MSBuild.exe Game\Game.sln /p:Configuration=Debug /p:Platform=x64`
  - エンジン由来の警告 LNK4099 は無視してよい
- Git: PATHに無いので Fork 同梱の git を使う
  `%LOCALAPPDATA%\Fork\gitInstance\<version>\cmd\git.exe`

## プレイ動画の確認と編集（`tools\video\`。リポジトリには入れない）
- 笠井が OBS の動画（`Videos\OBS\*.mp4`）をくれたら、コマを画像にして中身を確かめてから直す。ffmpeg は無いので、Media Foundation を使う自作の道具を使う
- `tools\video\Build.ps1` で `%TEMP%\CavernAmbushVideoTools\` に exe を作る（Visual Studio の cl を使う）
  - `FrameDump.exe <動画> <出力の頭> <開始秒> <終了秒> [間隔秒] [縮小率]` → BMP を書き出す。`tools\video\MakeContactSheet.ps1 -Folder <フォルダ> -Output <png>` で一覧の画像にして Read で見る（切り替えなど速い動きは 0.1 秒おきで見る）
  - `CutJoin.exe <動画>` でキーフレームの位置を出す。`CutJoin.exe <入力> <出力> <消す開始秒> <消す終了秒>` は再圧縮なしで切り取る（キーフレームでしか切れない）
  - `SpeedUp.exe <入力> <出力> <開始秒> <終了秒> <倍率>` は区間を倍速にする（倍率 0 で区間を消す）。再圧縮するので任意の位置で切れる。速くした区間の音は無音
  - デコーダーは 1080 の映像を 1088 行に詰めて出すので、色（UV）の位置はバッファの大きさから求める（1080 として扱うと緑の帯と色ずれが出る）

## ステージ・モデルの書き出し（3ds Max 2026 のバッチ）
- `3dsmaxbatch.exe tools\3dsMax\MakeStage1.ms` → `MaxData\Stage1.max` を生成（形・縮尺はスクリプト冒頭の定数）
- `3dsmaxbatch.exe tools\3dsMax\ExportTkm.ms -mxsString file:Stage1.max -mxsString names:Floor_Stage1,Wall_Stage1,Gate_Stage1,Desert_Stage1` → tkm を書き出し、各 tkm に `tkmOptimizer.exe <in> <out>` をかける
- `3dsmaxbatch.exe tools\3dsMax\ExportTkl.ms -mxsString file:Stage1.max -mxsString level:Stage1` → `Game\Assets\level3D\Stage1.tkl`
- `MakeStage1.ms` の主な定数: `g_playerStart`（開始位置）、`g_diveTunnels`（潜ったときだけ通れる抜け道。後ろの4本が門の横（北の端）から入って門より X＋ 側（奥）へ抜け、そこで3つに分かれてステージ2へ向かう分かれ道。そのため `G_GRID_MAX` の x を 4700 に広げた）、`g_stageExit`（正解の抜け道の奥。tkl の Point `StageExit`）、`lightData`（`Light_Daylight`／`Light_Lamp` の Point → ゲームでポイントライト。ランプは入口から門の横の抜け道の入口まで、進む道に沿って約600〜700おきに10個並べ、光で奥へ誘導する。ポイントライトは影を落とさないので、ランプの真下には小物を置かない（`stage_report.txt` に各ランプから一番近い小物までの距離が出る。200以上離す））、`EntranceBarrier`（透明な壁）。座標は Max の生の値 × `G_SCALE` = ワールド、ゲームでは (x, z, -y)
- 床と外の砂漠のどちらかを変えたら、継ぎ目がそろうように両方を書き出す
- ステージ2とボス部屋: `MakeStage2.ms`・`MakeBossRoom.ms`（共通の関数は `StageCommon.ms`。ステージ1は前のまま `MakeStage1.ms`）。形は冒頭の `g_caveEllipses`（部屋）・`g_caveCapsules`（通路）・`g_diveTunnels`・`g_plateaus`（高台：中心・半径・高さ）。高台は今は置いていない（`g_plateaus` は空。崖にすると CharacterController が床を突き抜け、ゆるい坂の丘にすると潜行中の盛り上がりが坂で浮いたので外した。床の崖・別メッシュの垂直な岩の台・中に当たり判定だけの台を重ねる案も外した）。書き出すのは `Floor_/Wall_/Gate_Stage2`・`Floor_/Wall_/Gate_BossRoom` と tkl の `Stage2`・`BossRoom`。地図と各点の天井までの高さは `MaxData\stage2_report.txt`・`bossroom_report.txt`（コミットしない）。tkl の Point は `PlayerStart`（潜ったまま始めるなら `PlayerStartDive`）・`StageBack`・`BossDoor`・`BossStart`・`Light_Lamp`・`Light_LampRed`（少し赤みの強いランプ）
- テクスチャは `texconv.exe -vflip -f BC7_UNORM -srgb -y -o Game\Assets\modelData <画像>` で DDS にする（k2 のツールは `C:\my\02_Git\01_k2Engine\GameTemplate\tools\3dsMaxScripts\`）
- 書き出し後にできる `MaxData\export_report.txt` と `*_backup.max` は消す
- プレイヤーの銃: `Downloads\m4a4.fbx` を `tools\3dsMax\MakeM4.ms` で `M4.max` にして `names:M4A4 flat:true` で書き出す（原点はスコープの接眼部、テクスチャは `MaxData\textures\m4\`）
- 潜行中の砂の盛り上がり: `MakeSandMound.ms`（平たい楕円の盛り上がり＋前と横に押しのけた砂のふち＋ノイズのひび。後ろに長い。平らなつばの部分は削って、盛り上がっているところだけ残す（`keepHeight`）。`names:SandMound` で書き出す）。α版の形のまま使う。坂に合わせて傾ける処理・ふちの下に広がるすそ・まん丸の形・尾を引く形・小さなこぶを重ねて揺らす凹凸型・床と同じ UV と法線マップは試したが、どれも外した（2026-11-18）。MAXScript では `-(x)^2` が「(-x) の2乗」になるので、マイナスは `-1.0 * x * x` と書く
- 潜る／浮上する切り替え（進み具合は `Player::UpdateSwitch`、カメラの動きは `PlayerCamera`。一人称・三人称の位置、沈む／跳ね上がる目線、揺れ、リーンの傾き、スコープのズーム、壁めり込み防止 `ResolveCollision`）は 1.6 秒（`CAMERA_BLEND_TIME`。0.8 秒は速すぎ、2.4 秒は遅すぎた）。潜るときは銃を浮上のときの逆の動きで下げて消す（進み具合 30% まで、`GUN_LOWER_RATE`。銃は沈む目線 `m_eyeHeight` に付いて動く）。始めから徐々に暗転し、進み具合 45〜55% は真っ暗、そこから明るくなる（`Player::GetSwitchDarkness`・`PlayerUI::UpdateSwitchFade`）。真っ暗の真ん中（時間順の進み具合 `GetSwitchProgress` の `SWITCH_CUT` 0.5）で一人称と三人称を切る。潜るときは一人称のまま目線が床まで沈み、切ったあと三人称のカメラが近くから後ろへ引き、盛り上がりがポンと出る（`EaseOutBack`）。浮上するときは盛り上がりが膨らんで揺れ、切った瞬間に砂が弾け、一人称の目線が床から跳ね上がる。切り替えの前後は小さく揺らす。暗転なしで一方向になめらかに移すだけの動きや、砂の画像で画面を覆う演出も試したが、今の形（暗転＋沈む／跳ね上がる動き）に落ち着いた
- 潜る／浮上するときの砂しぶきの粒: `MakeSandGrain.ms` で `SandGrain.max` → `names:SandGrain flat:true` で書き出す（テクスチャは床の砂と同じ）
- 浮上するときに舞う砂ぼこり: `tools\MakeEffectTextures.ps1` が `FX_SandDust.png`（ふちがぼけた丸、アルファ付き）も作る → `MakeSandDust.ms` で `SandDust.max`（20×20 の板1枚、+Z 向き）→ `names:SandDust flat:true` で書き出す。ゲームでは `SandDust.fx`（半透明、色と透明度を定数バッファで粒ごとに渡す）で描き、毎フレームカメラに向ける
- 銃口の光: `tools\MakeEffectTextures.ps1`（星形と炎のテクスチャ、`MaxData\textures\effects\`）→ `MakeMuzzleFlash.ms` で `MuzzleFlash.max` → `names:MuzzleFlash flat:true` で書き出す。原点は銃口で、+Z（Max の -Y）が撃つ向き。正面の星形の板1枚と十字に交わる炎の板2枚
- 敵の弾: `tools\MakeAmmoTextures.ps1`（真鍮と銅のテクスチャ、`MaxData\textures\ammo\`）→ `MakeEnemyBullet.ms` で `Downloads\Ammos.fbx` の中くらいの弾（`Cylinder.001` と `Cone`）を `EnemyBullet.max` にして `names:EnemyBullet` で書き出す。長さ20、原点は弾の中心で、+Z（Max の -Y）が弾頭
- 黒い穴のモデル（`MakeHole.ms`・`StageHole.tkm`）は今は使っていない
- マップに置く小物（`Prop_*`）: `Downloads` の4つの FBX（砂袋の壁は ProOptimizer で頂点を12%に削減）を `MakeProps.ms` で `Props.max` にして `ExportTkm.ms` で書き出す（原点は底面の中心、テクスチャは `MaxData\textures\props\` から `-w 1024 -h 1024` を足して DDS にする。木箱・木樽は FBX にテクスチャが無いので `tools\MakePropTextures.ps1` で自作し、`MakeProps.ms` より先に実行する）。配置は `MakeStage1.ms` の `propClusters`（Point の名前が tkm の名前になり、当たり判定も付く）。木箱・樽・ドラム缶・携行缶は大きさをそろえず、Point の scale で 0.8〜1.25 倍にばらつかせる（`G_PROP_SCALE_MIN/MAX`、乱数の種は固定）
- 武器庫の小物（Poly Haven、CC0）: `Downloads\PolyHaven\<名前>\` の 1K の FBX と `_diff_1k.jpg`・`_nor_dx_1k.jpg`（テクスチャは `MaxData\textures\props\` にコピーし、色は `-srgb`、法線は `-srgb` なしで DDS にする）を `MakeArmoryProps.ms` で `ArmoryProps.max` にして書き出す（`names:Prop_AmmoBox,Prop_StickGrenade,Prop_Machete,Prop_HandTruck,Prop_MilitaryCrate,Prop_AmmoCrate`。flat:true にするとファイルが倍以上になるので付けない）。実寸（cm）のまま使い、ProOptimizer で削る。手榴弾となたは寝かせる。`Prop_AmmoCrate` はふたの開いた古い軍用の木箱に弾薬缶7つと手榴弾2本を入れた1つのモデル（3つの材質）。配置はステージ1の抜け道の入口の前（`propClusters` の [3175, 420]）で、軍用の木箱を2段に積んで入口を正面から隠し、南の端（門の側）から回り込んで潜って入れるすき間を残す
- アジトの生活感の小物（2026-11-30）: Poly Haven（CC0）の12点（`Downloads\PolyHaven\`、1K の FBX、法線は API の `nor_dx` の jpg を別に落とす）と、ambientCG（CC0）の布（`Downloads\ambientCG\Fabric085/061/036・Carpet016`）。`tools\MakeHideoutTextures.ps1` がテクスチャを `MaxData\textures\props\` にそろえ、じゅうたん（キリム風の柄を自作し、織り目を重ねる）・毛布・布・寝袋の色を作る → `MakeHideoutProps.ms` で `HideoutProps.max`（`Prop_FirePit/BrassPot/EnamelPot/CeramicPot/Bucket/Stool/Table/Shelf/Basket/Branches/Rifle/RifleLean/Saber/SaberLean/Rug/Blanket/Bedroll/Cloth`。立てかけた物は上端が自分の +Y（背中側）へ12°傾く。布は木の柱2本と横木に掛けた形。腰掛けは小さすぎたので2.3倍）。DDS は 1024 にそろえる
  - 置き方: `propClusters` の回転に `"wall"` と書くと、近くの岩壁まで寄せて壁を背にする向きに回す（`wallPlacement`、`caveSDF` の傾きから求める。寄せる距離は62）。棚と布は必ず `"wall"` にする（布を部屋の真ん中に立てると、当たり判定で隠れ場所になる）
  - 敷物と毛布（`Prop_Rug`・`Prop_Blanket`）は小物の Point にせず、ステージのスクリプトが床の高さに沿わせた形を作って1つのメッシュ `Drape_<ステージ名>` にまとめる（`DrapeCommon.ms` の `buildDrapeMesh`。床から3.5浮かせ、毛布はさらに上。中心の1点の高さに平らに置くと、床の起伏で半分砂に埋もれた）。書き出しは `ExportTkm.ms ... names:Drape_Stage1`（ステージ2も同じ）。ゲームでは当たり判定なしで読む。ステージ1のブロックで `filein` した先のグローバルは、先に `global` で宣言しておかないと未定義になる
  - 武器は野営・寝床・台所の机・倉庫の木箱の上・樽の横にも置く（笠井の要望）。上に載せるのは高さが決まっている軍用の木箱（1段46・2段93）と机（53）だけ。樽と木箱は大きさがばらつくので立てかけるだけにする。立てかける物は、もたれる相手が自分の -Y 側（地図の下）にあるとき回転180
  - たき火: 小物 `Prop_FirePit` と同じ位置に Point `Campfire` を置くと、`MuzzleFlash.tkm` を上向きにした炎3枚がゆれ、暖色のポイントライトがゆらぐ（`Stage::AddCampfire`・`UpdateCampfires`。色 (3.2,2.0,1.0)・範囲380。11/11 に外したオレンジのランプと同じ強さにすると全部が黄土色に染まるので弱くしてある）
  - 当たり判定: 硬い物（たき火・机・棚・腰掛け・布・つぼ）は縦の箱、柔らかい物や小さい物（鍋・おけ・かご・薪・銃・刀・敷物・毛布・寝袋）は無し（`Stage.cpp`）
  - 配置はセット担当とレベルデザイン担当の2つの AI の案と批評で決めた。ステージ1は寝床 [-2800,150]・たき火と野営 [-200,600]・台所 [-100,960]・武器の壁 [-450,-640]・見張りの休憩所 [1500,-330]・倉庫 [2800,-480]。ステージ2は入口の見張り所・たき火と野営 [-180,760]・台所 [-20,1000]・兵舎・武器庫 [920,-690]・食料庫 [-330,-1780]。潜る道・巡回の線・抜け道の口・ランプの真下（200以内）は避ける。広間の戦う場所の真ん中に敷物を置かない（潜ると盛り上がりが突き抜けて見える）
- ステージ1の門（鉄の扉）: Poly Haven（CC0）の large_castle_door（`Downloads\PolyHaven\large_castle_door\`）の木の部分を、`tools\MakeIronDoorTexture.ps1` で rusty_metal_04 の錆びた鉄板に塗り替える（金具の部分は `_metal_1k.png` で見分けて元の色のまま。`MaxData\textures\props\Prop_IronDoor_diff.png`・`_nor.jpg`）→ `MakeIronDoor.ms` で `IronDoor.max`（扉の板だけ ProOptimizer で50%、原点は裏面の下の中心、+Z（Max の -Y）が正面）→ `MakeStage1.ms` が読み込んで `Gate_Stage1` にする（幅 `G_GATE_WIDTH` 260・高さ `G_GATE_HEIGHT` 340）。テクスチャは色だけ `-srgb`。現実の坑道や地下壕と同じく、扉は丸い岩に直接付けず、岩を掘った入口の奥の平らな壁に付ける: 洞窟の東の端を、`G_PORTAL_FACE_X`（3400）に向かって急に下がる凸凹の岩壁にし（`portalFaceCap`・`portalFaceX`、傾き `G_PORTAL_FACE_STEEP` 3）、そこに掘り込み `g_gateAlcove`（x 3250〜3480・半幅185、側面は少し揺らす `G_ALCOVE_SIDE_NOISE`、天井はアーチ `alcoveCeil`、床は平ら。`alcoveSDF`）を掘る。奥に扉を囲む岩の壁（まわりの岩に `G_HEADWALL_EMBED` 埋める）と扉の上の木の梁を置き、扉と一緒に `Gate_Stage1` の1つのメッシュ（材質3つ）にする。扉の手前の上にランタンを1つ吊るす。壁のモデルは Shell で洞窟の内側へ厚み40（ワールドで約43）が付くので、扉を囲む壁はその分と余裕（`G_SHELL_THICKNESS`・`G_HEADWALL_MARGIN`）だけ手前に置く（足りないと奥の岩が扉の前に出てふさぐ）。外した案: 洞窟の丸い天井の高さで扉の位置を決める（壁に埋まって見えた）、奥を平らな垂直の面にして四角い箱形に掘る（真四角すぎた）。天井の高さと掘り込みの地図は `stage_report.txt` の `gate profile`・`gate map`。ステージ2へ向かう抜け道の入口も、この岩壁に開く
- 盾持ち兵の盾とカギ: `tools\MakeArmoryTextures.ps1`（盾の鉄板とカギの真鍮のテクスチャを `MaxData\textures\props\` に自作）→ `MakeShieldKey.ms` で `ShieldKey.max` → `names:Prop_RiotShield,Prop_Key`（盾は原点が底面の中心で +Z（Max の -Y）が正面、カギは原点が中心付近）。テクスチャは `-srgb` 付きで DDS にする
- ステージどうしがつながって見える仕組み（2026-12-01、プレイ確認待ち）: ステージ1の正解の抜け道をマップの東の端（Max の生の値 [4700,480]）まで、ステージ2の戻る抜け道を西の端（[-3900,-300]）まで伸ばし、どちらも口を開けたままにする（天井と床は高さマップなので、グリッドの端で形が切れて口になる）。各ステージは相手の床と壁を見た目だけ、口どうしが重なるようにずらして置く（`Stage::InitVista`・`VISTA_CONFIGS`。ステージ1にはステージ2を (+8600,+780)、ステージ2にはステージ1を (-8600,-780)。高さは口の床の差 約10（report の `tunnel mouth` の値を `STAGE1/2_MOUTH_FLOOR_Z` に入れる））。ステージ1にはステージ2の入口の部屋のランプ2つ（光とランタン）も置く。このずらし方だと2つのステージは端で接するだけで重ならない。相手のステージは距離にかかわらず常に描く（`AddRenderObject`。口から3200以内だけにしたら、遠くから見た口の先が真っ黒の穴に見えた）。口のすぐ外に見えない壁（`barrierCollider`）を置いて外へ出られないようにする。ステージ2の開始位置は戻る抜け道の口から離して [-3450,-300] にした（始めから戻れる）。門の向こう: ステージ1の門の裏から東の端まで、人の高さの通路 `g_gateCorridor`（線分と半幅170、床は平らに0、天井はアーチで床+340〜400。`corridorSDF`・`corridorCeil`）を掘り、ステージ2にも入口の部屋から西の端まで同じ形の通路（床 -10.09、Max の生の値）を掘って口を重ねた。門のすき間から通路の先にステージ2の入口の部屋が見え、ステージ2からは通路の先にステージ1の門の裏（`Gate_Stage1` も見た目だけ置く）が見える。門の裏を通っていた行き止まりの抜け道の枝は北東 [4050,680] へ逃がした（その内壁が灰色の壁として門のすき間をふさいでいた）。通路の口にも見えない壁。共通の `StageCommon.ms` では `g_gateCorridor` が undefined なら通路なし（ボス部屋）。外した案: 抜け道の奥に光を置く（笠井の要望は「実際につながって見える」こと）
- ステージ2とボス部屋の小物の配置: 各スクリプトの `propClusters`（`StageCommon.ms` の `addPropClusters`。書き方はステージ1と同じ）。ランプから一番近い小物までの距離と、各まとまりの `caveSDF`（0 以下は洞窟の外）が report に出る
- 敵（SWAT）: 元データは `Documents\Swat`（CGTrader、Mixamo の骨）。`MakeSwat.ms` で `Swat.max` を作る（銃を右手に合体・頂点を18%に削減・待機/歩き/撃つ/倒れる/見回す/構えのキーを打つ）。テクスチャは `MaxData\textures\swat\` から 1K の DDS にする（敵は数が多いので軽さ優先）
  - `ExportTkm.ms -mxsString file:Swat.max -mxsString names:SwatSoldier -mxsString flat:true`（頂点の多いモデルは flat:true にする。false だと読み込み時の法線スムージングで Debug がほぼ止まる）
  - `ExportTka.ms -mxsString file:Swat.max -mxsString root:SWAT -mxsString clips:Swat_Idle:0:59,Swat_Walk:100:131,Swat_Shoot:200:209,Swat_Death:300:347,Swat_Look:400:489,Swat_Aim:500:529` → `Game\Assets\animData\`（構え・撃つは IK で両手を銃に合わせている）
  - ProOptimizer などモディファイアのボタン操作は、バッチでも `select` → `max modify mode` → `modPanel.setCurrentObject` してからなら動く
- ボス: 元データは `Downloads\Tactical_Soldier_02.Fbx(1).fbx`（CGTrader、Character Creator の人物。テクスチャは同じ場所の `.fbm`）
  - `MakeBossMixamo.ms` → `MaxData\Mixamo\Boss_ForMixamo.fbx`（表情の形・骨・帽子を消した T ポーズ）を Mixamo に上げて骨を付け、`Downloads` に `Rifle Aiming Idle` `Firing Rifle` `Toss Grenade` `Falling Back Death` `Hit Reaction`（FBX Binary・With Skin・30fps）を落とす（見本キャラのまま落とさないよう、ボスを上げた状態で落とす）
  - `tools\MakeBossTextures.ps1`（体と銃のテクスチャを `MaxData\textures\boss\` に `Boss_` を付けてコピーし、装備用の色を自作）→ `MakeBoss.ms` で `Boss.max`（体・服・ヘルメット＋ゴーグル・厚いベスト＋弾倉ポーチ・グレネードのベルト・ジェットパックを1つのメッシュにまとめ、Skin Wrap で骨を付け直す。装備は T ポーズの座標で作り、骨に 100% で固定。銃は `Downloads\m4-carabine` を 22% に削って右手に固定。5本のアニメーションを 0/100/200/300/500 フレームから並べる。銃口とジェットの噴射口に `BossMuzzle`・`BossJetL/R` の Point を骨の子として置く）
  - `ExportTkm.ms ... names:Boss flat:true`、`ExportTka.ms -mxsString file:Boss.max -mxsString root:BossRoot -mxsString clips:Boss_Idle:0:52,Boss_Shoot:100:107,Boss_Throw:200:266,Boss_Death:300:425,Boss_Hit:500:528`。テクスチャは体と銃を 1K、装備と目を 512 の DDS にする（Normal は `-srgb` なし）
  - グレネード: `MakeGrenade.ms` → `Grenade.max` → `names:Grenade`
- 陣地のランタン: `MakePropTextures.ps1`（金属・ガラス・ロープのテクスチャ）→ `MakeLantern.ms` で `Lantern.max` → `names:Prop_Lantern,Prop_LanternGlass,Prop_LanternRope` で書き出す。原点はガラスの中心（ロープは下端、長さ100）。ゲームでは `Light_Lamp` の位置に置き、天井までロープを伸ばす（`Stage::AddLantern`）。ガラスは `Emissive.fx` で光らせる
- UI の画像は `tools\MakeUISprites.ps1` で作る（`Game\Assets\sprite\UI_*.DDS`）。ボタンの絵 `UI_ButtonB/X/LT/RT` も自作（Xbox の配色）
- アウトゲームと場面のつなぎ（2026-11-30 に作り直し。プレイ確認待ち）:
  - タイトル（`Title`）: 背景は本物のステージ1。ランプの位置（`Stage::GetLampPositions`、入口から奥へ道順に並んでいる）の床から170の高さを Catmull-Rom でつなぎ、カメラが秒速110でゆっくり奥へ進む。終わりまで来たら暗くして最初に戻る。上に薄い暗幕・ビネット・砂ぼこり。決定するとカメラが床へ沈み、潜る音と砂色の暗転でゲームへ
  - 暗転 `Fade::StartFadeOut(時間, 色, 一言)`／`StartFadeIn(時間)`。抜け道は砂色で「砂の中を進んでいる」、ボスの扉は黒で「扉の奥へ進んでいる」、ボス撃破は1.2秒待ってから白っぽい金色、倒されたときは暗い赤（ゲームオーバー画面の背景と同じ色）
  - ステージに入ると左下にエリア名（`PlayerUI::ShowAreaTitle`、名前は `GameFlow::GetStageName`／`GetStageLabel`）
  - 倒されたとき: カメラが横に倒れながら床へ落ち（`PlayerCamera::GetDeathRate`）、銃が下がり、0.7秒で倒れる音、1.5秒で暗転
  - ゲームオーバー（`GameOver`）: 「GAME OVER」が縮みながら出る・ステージ名・ステージごとのヒント（`ChooseTip`）・最初からリトライを選んだ状態。リトライの暗転は0.45秒
  - クリア（`GameClear`）: 項目（タイム・倒した敵・リトライ）が0.45秒おきに滑り込んで数え上がる（値が変わるたびに小さく音）→ 0.5秒ため → ランクを3倍から叩きつけて揺れ・光・火花 → ランクごとの一言。A で演出を飛ばせる
- 物陰の高さ: 兵士は目の高さ165からプレイヤーの145を見るので、砂袋2段（約128）や木箱2段（92）は視線も弾も素通りする。隠れるための物陰は、砂袋を3段（上端約176）に積むか柱にする。木箱は弾薬や銃をしまう箱なので、塔のようにきれいに積まない（4段の塔は笠井の指摘で外した）。物陰の裏に物資置き場（ずらして2段の木箱・弾薬缶・開いた弾薬箱・台車）を置く
- 潜行中の三人称カメラも、右スティックの上下で見上げられる（`Player::m_divePitch`、上65°・下15°。上を向くほどカメラは床近くへ下がって寄り、見る先が上がる。`PlayerCamera::CalcThirdPerson`）。ボスが真上にいても見える
- 左上はステージ名と残りの敵（`PlayerUI::SetEnemyCount`、「STAGE 1   残りの敵 3」）。潜行中の表示は「潜行中／射撃不可」の2行。リロードのリングは 260
- HUD は画面の上側にまとめる（HP は左上、弾数は右上、潜行中の表示は上の真ん中）。操作ガイド（`PlayerUI::UpdateGuide`、弾数の下に上から並べる）: 今できる操作だけを「文字＋ボタンの絵」で出す。地上は 射撃 RT（弾0で薄く）・スコープ LT・潜る B、潜行中は リロード X（満タンなら出さない、リロード中は薄く）・浮上する B。切り替え中と死亡時は消す。文字は右寄せで、幅は文字数×`GUIDE_CHAR_WIDTH` で見積もっている

## エンジン利用時の注意
- エンジンのソースは Shift-JIS。基本的に編集しない（必要なときは相談してから）
  - 変更済み: `k2EngineLow.cpp` の左上のFPS表示は `K2_SHOW_FPS` を定義したときだけ出す
  - 変更済み: 被写界深度（遠くをぼかす）を使うため、`PostEffect.h`・`RenderingEngine.h` に `EnableDof`／`DisableDof` を追加し、`postEffect/Dof.cpp` のボケ画像を合成するスプライトの大きさを 1280×720 固定から `FRAME_BUFFER_W/H` に直した（そのままだと画面の中央の四角にしかかからない）。ゲームでは `Stage::InitLighting` で有効にし、`Stage` を消すときに無効にする（ゲームを終了するときは `g_renderingEngine` が先に `nullptr` になってからゲームオブジェクトが消えるので、デストラクタでエンジンを触るときは `nullptr` か確かめる）。ぼけ始め・最大の距離と濃さはゲーム側の `Game\Assets\shader\postEffect\dof.fx`（Shift-JIS・BOMなし）の `DOF_START`・`DOF_END`・`DOF_MAX_RATE`
  - 変更済み: `geometry/BSP.cpp` の `WalkTree` の空ループと、ノードへの `leafArray` のコピーを削除（Debug での tkm 法線スムージングが頂点数の2乗で遅くなっていたため。結果は同じ）
- 当たり判定のワイヤーフレームは Debug ビルドでのみ表示される
- CharacterController の座標は足元（カプセルの下端）
- `ModelRender` の視錐台カリングは AABB の8頂点を `|w|` で割って判定するので、カメラのすぐ横に広がる大きなモデル（砂漠など）は映っていても消える。その場合は `IRenderer` を継承して `Model` を持ち、毎フレーム `g_renderingEngine->AddRenderObject` する
- ポイントライトは `PointLight`（`Init` → 色・範囲・累乗を設定）。カメラ空間の座標を使うので毎フレーム `Update()` を呼ぶ
- 外の日差しはゲーム側の `Game\Assets\shader\DeferredLighting.fx`（Shift-JIS・BOMなし）で入口から外だけに付ける。ディレクションライト0が太陽（影あり）、ディレクションライト3は光ではなくパラメータ置き場（direction = 入口の x・ぼかす長さ・有効フラグ、color = 外の環境光）。設定は `Stage::InitLighting`。トーンマップとブルームはエンジン側でオフ
- エンジンのディファード以外（`model.fx` の半透明・フォワード）はこの切り替えを知らないので、使うときは注意
- `ModelRender.cpp` は `Draw(rc, 1)` と書かれているが、LevelRender で同じ名前の小物をインスタンシングでまとめても全部見えている（笠井が確認）。砂しぶきの `SandSplash` は粒ごとに ModelRender を持っている
- エフェクトは Effekseer のファイルが無いので、今はモデルをコードで動かして作る。光るものは `Emissive.fx` をフォワードで描き、`m_alphaBlendMode = AlphaBlendMode_Add`・`m_isDepthWrite = false`・`m_cullMode = D3D12_CULL_MODE_NONE` にすると黒い部分が消えて光だけが足される
- 撃ったときと着弾のエフェクトは `EffectManager`（Game が作る、`EffectManager::Get()`）にまとめている
- 砂袋の壁（`Prop_Sandbag*`）と武器庫の小物（軍用の木箱・弾薬を詰めた木箱・台車）は LevelRender に任せず `Stage::AddBoxProp` で読む（対象は `Stage::IsBoxProp`）。見た目はそのまま、当たり判定は形に沿って並べた縦の箱（`PROP_BOX_SHAPES`、Max のローカル座標の線分＋厚み・高さ。砂袋は継ぎ目を重ねる `jointOverlap` 0.5、木箱などは 0）にして、上に登れないようにしている。弾薬缶・手榴弾・なたは小さいので当たり判定なし（`NO_COLLISION_PROPS`）。メッシュの当たり判定だと、丸い袋の斜面をキャラが登ってしまい、細かい三角形との判定でとても重くなるため。見た目は同じ名前ごとに1つの `ModelRender` にまとめてインスタンシングで描く（`Stage::PropGroup`・`InitPropGroups`、毎フレーム `UpdateInstancingData`）。1個ずつ `ModelRender` を作ると、小物を増やしたステージ2への切り替えで「DescriptorHeap::Commit ディスクリプタヒープの作成に失敗しました」で落ちた（2026-11-30）
- 潜行中のカプセルは、エンジンの CharacterController が「下向きにゆるく傾いた天井」を壁と見なさずにすり抜けるので、`Player::IsDiveHeadBlocked` で体の中心の上（高さ60まで、半径10の球）をスイープして止め、当たったら X か Z だけの移動に切り替える（`LimitDiveMove`）。抜け道（`MakeStage1.ms` の `G_TUNNEL_HALF_WIDTH` 95・`G_TUNNEL_HEIGHT` 135）は横をまっすぐ立てた箱形にして、ゆるい天井の斜面を作らない。壁モデルの厚み（Shell 40）の分だけ天井は低くなり、床からの隙間は約101（潜行中のカプセル80は通れ、浮上中の170は通れない）。広げすぎると洞窟の壁ごと削れて抜け道に見えなくなる
- 保険として、真上に天井が無い位置（＝マップの外）に出たら、または最後に立っていた地面より 400 以上下に落ちたら、その地面の位置に戻す（`Player::HasCeilingAbove`・`m_safePosition`・`FALL_RESET_DEPTH`）
- CharacterController は、法線と上向きの角度が54°未満を床、54〜126°を壁として扱い、床は体の中心から下へ調べる。床の面が急に高くなっていると（高さマップの崖など）中心が面の下に入って突き抜けるので、段差の当たり判定は垂直の壁を持つ物体で作るか、54°未満のゆるい坂にする
- 音は `Game\Assets\sound\<SoundId の名前>.wav`（16bit PCM）。`SoundList.h` の `SoundId` と名前の表に足すだけで、最初に鳴らすときにまとめて登録される。ファイルが無い音は鳴らないだけで落ちない。`Play`（2D）／`PlayAt`（カメラからの距離で音量を下げる）／`PlayLoop`・`StopLoop`（ループ。鳴り終わると消える普通の音と違い、自分で止めて消す）
- ゲーム中の BGM `GameBGM`（`Downloads\BGM.wav`、約139秒）は `Game` がループで鳴らす（`Game::UpdateBgm`。音量 0.35、始めに1.5秒でフェードイン、クリア・ゲームオーバーの暗転に合わせて1秒でフェードアウト、`Game` を消すときに止める）
- 兵士の足音 `SoldierStep` は1歩分の短い音で、歩きアニメーション（1周 1.067 秒で2歩）に合わせて 0.533 秒×アニメ速度ごとに `PlayAt` で鳴らす（`Soldier::UpdateFootstep`、範囲 1600）。何歩も続く録音なら1歩だけ切り出して置く
- 音の取り込みは `tools\ConvertSound.ps1 -Source <mp3かwav> -Name <SoundIdの名前>`（mp3 は WinRT の MediaTranscoder で wav にし、24bit などは fmt と data だけの 16bit に直す。ffmpeg は無い）。効果音ラボはスクリプトからのダウンロードを 403 で弾くので、ダウンロードは笠井がブラウザで行う
- LB2・RB2（アナログのトリガー）は、エンジンが「0 でなければ押している」と判定するので、押し始めと離すときに値がちらついて `IsTrigger` が何回も立つ。1回押しを数えたいときは、少しの間離れていないと「離した」と見なさない処理を挟む（`Player::UpdateShotTrigger`）
- テクスチャのファイル名は短くする（色と法線の名前を足して約60文字以内）。エンジンの `MeshParts.cpp` がマテリアルの見分けに `char materiayKey[MAX_PATH]` へシェーダー名・設定値・テクスチャ名をまとめて `sprintf_s` するので、`bolt_action_rifle_7_62_nor_dx_1k.jpg` のような長い名前だと起動時に「Buffer too small」で落ちる。Poly Haven の物は `hp_<短い名前>_diff_1k.jpg` に名前を変えて使う（`MakeHideoutTextures.ps1`）
- フォント（太字）には ▶ ！（）が無い。使う前にグリフがあるか確かめる
- `FontRender::SetText()` は渡した文字列を書式として `swprintf_s` し直す。`%` を表示したいときは `%%` にして渡す（そのままだと実行時エラー）

## 作業ログ

要点だけ書く。仕様やルールは上の各節に反映し、ここに重複させない。「次回」と「未決定」は最新の日にだけ残す。

### 2026-10-20
- 実装: `Player`（移動・一人称カメラ・重力）、`BackGround`（BoxCollider の仮ステージ）
- 環境整備: git / ビルド確認 / CLAUDE.md

### 2026-10-21
- Notion のタスク表を整理（名前・内容・追加タスク・予備日・段々のタイムラインビュー）。コード変更なし

### 2026-10-23
- 実装: `Stage`（LevelRender で Stage1.tkl を読み込み、PlayerStart・Hole_ をフック）。`BackGround` は削除
- 3ds Max をバッチで動かすステージ制作の流れを用意（`tools/3dsMax/`）

### 2026-10-26
- 実装: 潜行／浮上の切り替え（B）、潜行中の三人称カメラとの切り替え（切り替え中は移動不可・三人称は上下視点なし）、射撃（RB2、`SandBullet`）

### 2026-10-27
- 実装: 弾数（10発）と潜行中だけのリロード（X、1発ずつ補充）、`PlayerUI`（照準・弾数表示）、一人称の仮の銃モデル（`Gun.tkm`）
- ステージ1を本番用の洞窟に作り直し（一本道・床は砂・壁と天井は岩、ambientCG のテクスチャ）。tkl もスクリプトで書き出すようにした
- Notion: Aランク向けにタスク追加（隊長の攻撃・アウトゲーム演出・エフェクト・SE）、ミニマップは保留、α版のタスクを3日前倒し

### 2026-10-29〜11-04
- プレイヤー: HP・被弾・無敵時間、HP0で暗転してゲームオーバー画面へ（`Fade`・`GameOver`、A でリトライ）
- HUD の作り直し（`PlayerUI`）: HP バー、弾の残数マーク、照準、ヒットマーク、ダメージ数字、潜行中の表示、リロードのリング、被弾時の赤い縁。画像は `MakeUISprites.ps1` で生成
- 潜行中の砂の盛り上がり（`SandMound`）
- 敵の土台: `EnemyBase`（HP・被弾・倒れて沈む）、`EnemyBullet`、当たり判定の共通処理 `HitUtil`
- 雑魚兵 `Soldier`: 巡回・発見（！）・攻撃・警戒（？）。潜行中のプレイヤーに正面から近づかれると警戒し、5秒で攻撃
- 雑魚兵の見た目を SWAT モデルに（`MakeSwat.ms`・`ExportTka.ms`、待機・歩き・撃つ）
- エンジン: 左上の FPS 表示を `K2_SHOW_FPS` 定義時だけにした
- `CREDITS.md` を追加

### 2026-11-05
- プレイヤーの銃を M4A4 に変更。LB2 でスコープをのぞく（ズーム・視点と移動の減速・スコープ画面）、腰撃ちは銃口から照準先へ撃つ
- 雑魚兵: 構え（IK で両手を銃に合わせる）・倒れる・見回すアニメーション、障害物に引っかかったら横に避ける、狙う高さと弾の出る位置を銃口に
- コード整理: `MathUtil`・`ObjectNames` に共通処理と名前をまとめ、古い仮モデル（Gun / TempSoldier / Blaster）を削除
- 購入素材の元データを `.gitignore` に入れ、履歴を書き換えて公開リポジトリから除いた

### 2026-11-06〜11-09
- 開始時の向きを右に90°、スコープの倍率を下げた（コードは 1.25 倍）
- 雑魚兵: 攻撃中に一定時間ごとに横や前後へ位置を変える（`UpdateAttack`・`ChooseAttackMove`・`IsReachable`）。物陰に隠れる動きとアニメーションは試したが外した
- 三人称カメラの壁めり込み防止（球のスイープでカメラを手前に寄せる `ResolveCameraCollision`）
- エンジン: `BSP.cpp` の空ループ削除で Debug の起動を高速化（相談の上）
- ステージ1を0.7倍に縮小（`G_SCALE` 1.071）。ゲート・兵士の位置も合わせた
- 小物の取り込み `MakeProps.ms`（木箱・樽・ドラム缶・携行缶・UAZ）と配置 `propClusters`。木箱と樽のテクスチャは `MakePropTextures.ps1` で自作
- 遅れていたタスクを実装: 敵の全滅で門の横の穴から進める（穴のモデル `StageHole` も作成）、クリアタイム計測（`Game::GetClearTime`）、仮のクリア画面 `StageClear`、画面上部のメッセージ（`PlayerUI::ShowMessage`）
- 雑魚兵を9人→6人に

### 2026-11-10
- 砂袋の壁（直線・弧・L字）を取り込み（頂点を12%に削減、1.15倍）。入口に2段積みのバリケード、ほかに陣地を5か所
- 木箱・樽・ドラム缶を18個に減らし、携行缶は車の近くだけに。小物は全部で40個
- 敵の撃破エフェクト（砂粒が飛び散る）は作ったが、不要とのことで削除
- 内容ごとに5回に分けてコミットし Push。古い履歴の `backup-before-rewrite` ブランチを削除
- （ここから下は同じ日の後半。まだコミットしていない）
- 画面の流れ: `GameFlow`（現在のステージ・リトライ地点・カギ・合計タイム・リトライ回数。`FindGO` か `NewGO` で常駐）、仮の `Title`（A でスタート）、`GameOver` をメニュー化（リトライ／タイトルへ、十字キーとスティック）、`StageClear` → `GameClear` に改名（合計タイム・リトライ回数を表示し、A でタイトルへ）。`Fade::Get()` を追加。`main.cpp`（Shift-JIS）は `Title` から始まる
- 開始直後に撃たれる件: 開始位置を洞窟の入口側の通路 `g_playerStart = [-3950,-1250]` に移し、最初の見張り（`Game.cpp` の SOLDIERS[0]）は入口の通路の出口を向いて立つ。潜ったときだけ通れる低い抜け道 `g_diveTunnels` を4本追加（地図は `MaxData\stage_report.txt` に出る。このファイルはコミットしない）
- 潜行中のプレイヤーは低いカプセル（`m_diveCharaCon`、高さ合計80）に切り替える。天井が低くて浮上できないときは「天井が低くて浮上できない」と出す（`Player::HasHeadroom`・`SetDiveBody`）
- 開始位置の裏を洞窟の入口に: 入口の外は砂漠（`Desert_Stage1`）と昼の空（`skyCubeMapWild`、カメラに追従、`Stage::InitSky`）。入口には透明な壁（tkl の Point `EntranceBarrier`、`Stage::InitBarrier`）。遠くの岩山は不要とのことで削除
- ライティング: 洞窟らしく暗くした（太陽を0、環境光 0.16）。tkl の Point `Light_Daylight`（入口の光）と `Light_Lamp`（13個、陣地の上）からポイントライトを作る（`Stage::AddPointLight`）。ランプのモデルはまだ無い
- 床と砂漠の UV はワールド座標の真上からの投影にして継ぎ目をそろえた（`finishGroundMesh`、300 で1枚）
- 笠井の確認: ゲームループ（仮）・入口と透明な壁・洞窟のライティングは OK。床と砂漠の境目の線はまだ見えた。抜け道で潜行中にマップの外に出た
- 境目の対策: 砂漠の専用シェーダー（OutdoorLit.fx）をやめ、砂漠も普通のディファードで描く（`m_outdoorModel` を毎フレーム `AddRenderObject`）。日差しは `DeferredLighting.fx` で入口から外だけに足すので、床と砂漠が同じ光の計算になる。太陽は洞窟の奥側の上から当て、入口の外に岩の影が落ちるようにした
- 抜け道の不具合: 天井の低いゆるい斜面をエンジンの当たり判定が壁と見なさず、すり抜けていた。頭の判定（`Player::IsDiveHeadBlocked`）だけでは直らなかったので、抜け道の横を垂直に作り直してステージを書き出し直した（ゆるい斜面は415枚→2枚、残りは洞窟の中の岩の柱）。一度広げすぎて壁ごと削れたので、幅95・高さ135に戻した。真上に天井が無い位置に出たら戻す保険も入れた
- 陣地のランタンを追加（`MakeLantern.ms`、`Stage::AddLantern`、`Emissive.fx`）。13個のランプの位置に天井からロープで吊るす
- 笠井の OK が出たので内容ごとにコミットして Push。Notion の画面切り替え・ゲーム全体の流れのタスクを完了にした
- 砂しぶき（`SandSplash`、Player が持つ）: 潜る瞬間・浮上する瞬間に砂粒（`SandGrain.tkm`）を足元から飛ばす。重力で落ちて床に着き、最後に縮んで消える（`Play`・`Spawn`・`Update`・`Draw`）。Notion のタスクは「進行中」

### 2026-11-11
- 砂しぶき: 潜るときは OK。浮上のときは「周りの砂がボコボコするくらい」にしたいとのことで、高く吹き上げるのをやめ、周りに小さな砂の山（`SandMound.tkm` を小さくしたもの）を時間差で7つ盛り上げて沈め、そこから砂粒を少し跳ねさせるようにした（`SpawnBump`・`SpawnBumpGrains`・`UpdateBump`）
- 笠井の OK が出たのでコミットし、Notion の「潜行時の砂しぶきエフェクトの制作」を完了にした。同じ木箱・樽が複数あっても全部見えていることも確認してもらった
- マズルフラッシュと着弾のエフェクト（`EffectManager`）: 撃つと銃口に星形＋炎の光（加算合成、0.06秒）と、まわりを照らす一瞬のポイントライトが出る（プレイヤーは小さめ、雑魚兵は大きめ）。砂弾が壁や床に当たると砂粒が跳ね、敵に当たるともっと多く跳ねる。敵の弾が壁に当たると小さな砂粒が少し跳ねる（`PlayMuzzleFlash`・`PlayBulletImpact`・`PlayEnemyBulletImpact`、砂粒は `SandSplash::PlayImpact`）。Notion のタスクは「進行中」
- 壁・床・小物・兵士が全部同じ色に見える件: テクスチャは砂（平均 R179 G151 B114）と岩（R92 G79 B73）で違うが、ランプの光が強いオレンジ（7, 4.2, 1.8）で範囲も広く、全部を同じ黄土色に染めていた。ランプを白っぽい暖色（5.2, 4.2, 3.0）・範囲700・累乗2.0に、洞窟の環境光を少し青みのある中性色（0.11, 0.115, 0.13）にした（`Stage.cpp` の `LAMP_*`・`CAVE_AMBIENT`）
- マズルフラッシュ・着弾・ライティングの色とも笠井の OK。コミットして Notion の「マズルフラッシュ・被弾エフェクトの制作」を完了にした

### 2026-11-12〜11-14
- 敵の弾を `Ammos.fbx` の中くらいの弾のモデルに（`MakeEnemyBullet.ms`、飛ぶ向きに弾頭を向ける）
- 効果音（`SoundList.h`・`tools\ConvertSound.ps1`）: 射撃・リロード（1発ごと）・構える（浮上したときだけ）・弾切れ・潜る・浮上・満タン・スコープ・敵の銃声・敵が倒れる・発見・メニューのカーソルと決定・兵士の足音（歩きに合わせる、素材待ち）。弾切れの音はトリガーのちらつきで連打になっていたので直した（`UpdateShotTrigger`）。音のファイルは再配布禁止なので `.gitignore` に入れた
- ステージ2への道: 全滅で開く黒い穴をやめ、門の横から入る潜ったときだけ通れる抜け道を3つに分け、正解の奥 `StageExit` に着くとクリア（仮）
- 砂袋の当たり判定を縦の箱に（上に乗れて重くなっていた）、残弾数の表示サイズをそろえた
- 外部レビューを受けて: 浮上時と潜行中の移動で砂ぼこり（`SandDust.fx`・`SandSplash::SpawnDust`）、ランタンを奥への道に沿って10個並べ直し、真下に物を置かない
- 潜る・浮上するの見せ方を何度も試した（画面を砂で覆う→外した、一方向のなめらかな移動→分かりにくい）。今は 1.6 秒で、暗転＋目線が沈む／跳ね上がる＋盛り上がりがポンと出る／膨らんで弾ける。潜るときは銃を下げて消す。切り替え中は敵・敵の弾・クリアタイムを止め、弾は当たらない（見つかるかは切り替え前の状態）
- 盛り上がりのモデルを作り直し（平たい形、ふちを削る）、移動中は後ろに小さな盛り上がりの跡
- 小物（木箱・樽・ドラム缶・携行缶）の大きさを 0.8〜1.25 倍にばらつかせた
- 被写界深度（遠くをぼかす）を有効に（エンジンの変更は上の節。今は 1200〜2500 で強さ 0.3）。終了時にデストラクタで落ちていたのを直した
- UI: 状態に合わせた操作ガイド（ボタンの絵を自作）、HP・弾数・ガイドを画面の上側へ、「潜行中 射撃不可」を大きく。Select（スペース）で被ダメージのデバッグ処理を削除
- 動画の編集（指定区間の切り取り・倍速）は Media Foundation の自作ツールで対応した（スクラッチに置いてあり、リポジトリには入れていない）
- 外部レビュー（2026-11-14 に笠井が受けた）: 砂から浮上するときに、砂の粒子が舞うエフェクトがあるとより良い。Nova Shader（Unity 用のエフェクト向けシェーダー）を勧められたが、k2Engine では使えないので、同じ考え方（ふわっと漂う細かい砂ぼこり）を自前で作る。ほかに、光るもの（ランタン）を奥へ向かって置いていけば、UI で「奥へ進め」と書かなくてもプレイヤーは光の方へ進む／ランタンの真下に物があると陰影に違和感が出るので避ける、とのこと

### 2026-11-15〜11-18
- ゲーム中の BGM（`GameBGM`、`Game::UpdateBgm`。音量は笠井の指示で 0.35）
- 被写界深度の実装方法と仕組みの解説ページ（Artifact）を作った。`hexaBlur.fx` の `BLUR_TEX_W/H` も 1280×720 のままで、1920×1080 ではボケが約1.5倍になっている（見た目は OK なのでそのまま）
- Claude と Visual Studio のキャッシュを整理（`Game\.vs`・`%TEMP%\VC++`・`VSTelem`、約6GB）
- ボス: 最初の候補（MetaHuman 用の服だけの FBX）は頭・テクスチャ・アニメーションが無く不採用。Tactical Soldier 02 を Mixamo で骨付けし、ヘルメット・ベスト・ポーチ・グレネードのベルト・ジェットパック・銃（m4-carabine）を付けた（手順は上の節）。ゲーム側は `Boss`（浮遊・移動・ライフル4連射・グレネード3連投・被弾・撃破で落下→クリア）と `Grenade`。今はステージ1の真ん中の広間（`Game.cpp` の `BOSS_TEST_X/Z`）に仮置き。1.25倍に拡大。HP半分でのムービー＋地上戦は途中まで書いたが、ボス部屋の1対1で入れることにして外した
- `EnemyBase` に `UseGravity`・差し替えられる `UpdateDeath`・`m_modelScale`・`GetHp/GetMaxHp` を追加
- Notion: 「ボス：モデル・アニメーションの組み込み」を完了、ボスのほかのタスクと「BGMの制作」は進行中（プレイ確認待ち）

### 2026-11-18（ステージ2・ボス部屋）
- ステージ2とボス部屋のマップを 3ds Max のスクリプトで作った（`MakeStage2.ms`・`MakeBossRoom.ms`、共通の関数は `StageCommon.ms`）。ステージ2は大きな広間＋入口・兵舎・倉庫・北東の部屋・隊長の部屋、潜ったときだけ通れる抜け道が2本、奥に扉（`BossDoor`）。ボス部屋は別のマップで、ボスは tkl の `BossStart` から出す
- ステージの流れ: `GameFlow` にステージ1・2・ボス部屋の tkl を並べ、`StageExit`（潜って着く）・`BossDoor`（浮上して近づく）で次へ。ステージ2は戻る抜け道の中で潜ったまま始まる（`PlayerStartDive`・`Player::SetStartDiving`）。ボス部屋ではリトライなし（`GameFlow::CanRetry`・`GameOver`）。リトライ前の時間も合計タイムに足す（`AddPlayTime`）
- 高台: 床の崖・別メッシュの岩の台・当たり判定だけの台・ゆるい坂の丘を試したが、床の突き抜けや潜行中の盛り上がりの浮きが直らず、高台そのものをやめた。保険として、最後に立った地面から 400 以上落ちたら戻す（`FALL_RESET_DEPTH`）
- 潜行中の砂の盛り上がり: 坂に合わせて傾ける・すそ・尾を引く形・こぶを揺らす凹凸型を試したが、α版の形に戻した（試した案は上の節）
- ステージ1: 奥の UAZ を壁から約100離した。ステージ2へ向かう抜け道を、門の横から門より X＋ 側（奥）へ抜けて3つに分かれる形にした（`G_GRID_MAX` の x を 4700 に）
- 素材探しは Claude が行い、ダウンロードの前に笠井が確認する決まりにした。抜け道の入口を隠す物として Poly Haven（CC0）の ammo_box・wooden_military_crate・old_military_crate・stick_grenade・machete・hand_truck を `Downloads\PolyHaven\` に落とした（まだ取り込んでいない）

### 2026-11-19〜11-24
- 抜け道の入口のカモフラージュ: Poly Haven（CC0）の6つを `MakeArmoryProps.ms` で取り込み、入口の前に武器庫の一角（軍用の木箱の2段積み・弾薬を詰めた木箱・なた・弾薬缶・台車）。当たり判定は縦の箱で登れない（`Stage::AddBoxProp`）
- 潜る・浮上するときに敵の「!」「?」が止まって見えた件: 切り替え中も頭の位置に付いて動き、暗転と一緒に消える（`EnemyBase::UpdatePaused`・`GetSwitchDarkness`）
- ボス: 距離で手榴弾の確率を決める（`GRENADE_CHANCES`、真下60%・〜600は35%・〜1000は20%・それより遠いと15%）、手榴弾は1回1つで投げたあと2秒は投げない、ライフルは4〜8連射、同じアニメーションを続けて頼むと流れなかったのを直した（`Boss::PlayClip`）。被弾後の無敵時間は0.5秒のまま
- 以下は笠井の離席中にまとめて実装（どれもプレイ確認待ち）:
  - 盾持ち兵（`Soldier` の `enType_Shield`）: 前方70°以内からの砂弾を防ぐ（`CanTakeDamage`）、HP70、近づいてくる（好む距離380）、撃つ間隔1.5秒、盾のモデル（鉄板の盾、倒れると盾が床に落ちる）
  - 隊長（`enType_Captain`）: HP120・1.12倍。物陰を探して隠れ（プレイヤーから見えず、横に80出ると見える位置を16方向×2距離で探す `FindCover`）、横に出て体を傾け2〜3発撃って戻る（`UpdateCaptainAttack`・`UpdateLean`）。7秒ごとに手榴弾（距離300〜1200）。隠れ場所が見つからないときは雑魚兵と同じ動き。倒すとカギを落とす
  - ステージの流れ: 倒した兵士の引き継ぎ、ステージ2→1へ戻る道、ボスの扉の条件（全滅＋カギ）、カギ（`KeyItem`、光って回る）
  - ステージ2に兵士9人（雑魚5・盾3・隊長1）と小物18か所、ボス部屋に隠れる場所8か所
  - UI: 残りの敵の数（全滅すると「このエリアの敵を全滅させた」）、隊長のカギの表示、ボスの HP バー（戦闘が始まると出る）
  - プレイヤーのリーン（LB 左・RB 右、浮上中だけ。目線を横に38ずらして9°傾ける。壁があれば手前で止まる。銃も一緒に動く `Player::UpdateLean`）
  - タイトル: 文字が上から落ちてくる・砂ぼこりが舞う・光がゆらぐ、メニュー（はじめる／あそびかた）、あそびかたのページ
  - クリア画面: タイムが数え上がり、ランク（S: 5分以内・リトライ0、A: 10分以内・1回まで、B: 10分以内・3回まで、それ以外 C。`GameClear.cpp` の `RANK_RULES`）がポンと出る
- Notion: 上の実装に当たるタスクを「進行中」にした（完了は笠井の OK 待ち）
- クリアのランクの基準を変更。ステージ1の門を Poly Haven の城の大扉を錆びた鉄に塗り替えたものに差し替え、壁に埋まって見えたので、洞窟の奥を急な岩壁にして、アーチ天井の掘り込みの奥に付けた（平らな面＋箱形は真四角すぎて外した。プレイ確認待ち）
- 次回: 上の実装のプレイ確認と調整（隊長の隠れ方・盾の位置と大きさ・兵士の配置・ランクの基準）。ボス部屋の1対1（HP半分でジェットパックが壊れて地上戦）。ボス部屋に入るときのムービー。ステージ2・ボス部屋の扉のモデル（ステージ1と同じ鉄の扉を使えるか）。兵士の足音の素材（`SoldierStep`）
- 未決定: Notion の期日の組み直し（ボスを先にやったので、隊長・ボスのタスクの期日が実際とずれている）、Notion のステータス（砂の盛り上がり・ステージ1の配置・障害物モデル・全滅で進める・クリアタイムは笠井のOK待ち）、「敵の撃破エフェクトの制作」タスクの扱い、「潜れない場所の判定」（保留中）、スコープ倍率の仕様（上の節は1.5倍、コードは1.25倍）、ランタンを自作の仮モデルのままにするか、黒い穴のモデル（`MakeHole.ms`・`StageHole.tkm`）を消すか、効果音を提出用データにどう入れるか、グレネードの爆発音とジェットの音（`GrenadeExplode`・`BossJet`、ファイル待ち）、ステージ2・ボス部屋のプレイ確認（扉・戻る抜け道 `StageBack` はまだ置いただけ）、隊長と盾持ち兵の見た目（今は雑魚兵と同じ SWAT で、隊長は少し大きいだけ。盾は手の位置と合っていない）、操作ガイドにリーンを出すか（ボタンの絵が LB・RB 分ない）
- 保留: CREDITS.md に素材の配布ページを追記（木箱と樽・ドラム缶と携行缶・UAZ・砂袋・Ammos.fbx・効果音ラボ・AudioStock の発砲音・Tactical Soldier 02・m4-carabine・BGM。リンク待ち）、企画書のファイル名と中身にフルネーム・学校名が入っている件（笠井の判断待ち）、カギを拾う音（今はメニューの決定音）

### 2026-11-25〜12-01（質の底上げ）
- 小さな直し: タイトルの文字を落とさずにフェードで出す、「あそびかた」とサブタイトルを消して「はじめる」を左へ・動かさない（大きさのゆれは残す）、カメラ処理を `PlayerCamera` に分離、FontRender の影（`SetShadowParam` は8方向の縁取り）の説明
- 「任天堂のゲームほどの質に」という依頼で、ほかの AI（受賞作や GDC の講演を調べる役・レベルデザインを批評する役）の意見を取り入れて、アウトゲームと場面のつなぎを作り直した（上の節）。マップの物陰が低すぎて視線も弾も素通りしていた件を直した
- 笠井の試遊とフィードバック（11/30）: ボス戦で潜行中に上が見えない→見上げられるように、遷移の一言の文章は後で一緒に考える、木箱4段の塔は不自然→砂袋の壁＋物資置き場に、「潜行中／射撃不可」を2行に、左上にステージ名、リロードの UI を大きく、門の向こうや抜け道からつながったステージが見えるとよい。Gemini の参考画像から「アジトに生活感がなく閉塞的」と気づいた→ Poly Haven・ambientCG の小物で寝床・野営・台所・武器の壁・倉庫を作った（配置はセット担当と批評役の AI で決めた）。武器はもっと立てかけたり上に置いたりしてよい、敷物が砂に埋もれる→床に沿わせた、テントがあると寝ている場所が分かる
- 起動時の「Buffer too small」（テクスチャ名が長い）と、ステージ2へ移るときの「ディスクリプタヒープの作成に失敗」（小物ごとの ModelRender）を直した（上の節の注意）
- ステージのつながり: 門のすき間・抜け道の口からそれぞれ相手のステージが見える仕組み（上の節）。1回目（門の裏にずらして置く）・2回目（抜け道の口だけ）は門の向こうが灰色の壁のままだったので、3回目で門の裏に通路を掘った
- 11/19 から 11/30 までの作業を内容ごとに4つ＋文字コードの直しの計5コミット。被写界深度ガイドと `tools\video\` は入れないことになり `.gitignore` へ（この変更と 12/01 の門の通路はまだコミットしていない）
- 次回: 門の通路と抜け道の口のつながりのプレイ確認。Sketchfab の5点（麻袋・寝袋・テント・銃架・じゅうたん）の取り込み（笠井がダウンロードしたら。テントは兵舎に）。ステージ2の野営に変化（鍋の三脚・食器）。遷移の一言の文章を一緒に考える。ボス部屋の1対1・入るときのムービー・兵士の足音・たき火の音
- 未決定: 上の 11/19〜11/24 の未決定に加えて、エリア名（「砂賊の坑道」「賊の本拠地」「頭目の間」は仮）、タイトル・クリア・ゲームオーバーの曲や環境音（素材が無い）