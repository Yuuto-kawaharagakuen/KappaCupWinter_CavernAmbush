fileIn ((getFilenamePath (getThisScriptFilename())) + "StageCommon.ms")
(
	resetMaxFile #noPrompt
	units.SystemType = #Centimeters
	units.DisplayType = #Metric
	units.MetricType = #Centimeters
	seed 20261119

	local scriptDir = getFilenamePath (getThisScriptFilename())
	local projDir = pathConfig.normalizePath (scriptDir + "..\\..\\")
	global g_texDir = projDir + "MaxData\\textures\\"
	local outFile = projDir + "MaxData\\Stage2.max"
	global g_fxFile = "C:\\my\\02_Git\\01_k2Engine\\GameTemplate\\tools\\3dsMaxShader\\k2EngineShader.fx"

	global G_GRID_MIN = [-3900, -2900]
	global G_GRID_MAX = [4300, 2900]
	global G_GRID_STEP = 56.0
	global G_SCALE = 1.071
	global G_MAX_HEIGHT = 700.0
	global G_FALLOFF = 450.0
	global G_OUTSIDE_DEPTH = -250.0
	global G_NOISE_SEED = 11.3
	global G_TUNNEL_HALF_WIDTH = 95.0
	global G_TUNNEL_HEIGHT = 135.0
	global G_CLIFF_NORMAL_Z = 0.55
	global G_PLATEAU_HEADROOM = 380.0

	global g_caveEllipses = #(
		#([0, 0], [1500, 1100]),
		#([-2900, -300], [600, 480]),
		#([-1500, 2000], [750, 550]),
		#([200, -2050], [850, 550]),
		#([1700, 1850], [800, 620]),
		#([2900, 0], [750, 650])
	)
	global g_caveCapsules = #(
		#([-2400, -250], [-1350, -150], 260),
		#([-1050, 750], [-1350, 1550], 260),
		#([150, -1000], [200, -1600], 280),
		#([950, 800], [1350, 1350], 260),
		#([1350, 0], [2250, 0], 280),
		#([3500, 0], [4000, 0], 200)
	)
	global g_diveTunnels = #(
		#([-3350, -300], [-3900, -300]),
		#([-850, 2250], [0, 2500], [950, 2350]),
		#([1000, -2150], [2000, -1550], [2650, -700])
	)
	global g_plateaus = #()
	global g_gateCorridor = #(#([-3960, -780], [-3350, -780], [-2950, -450]), 170.0, -10.09, 400.0, 340.0)
	local playerStartRaw = [-3450, -300]
	local stageBackRaw = [-3800, -300]
	local bossDoorRaw = [3880, 0]
	local doorRaw = [4030, 0]

	local matSand = makeStageMat "M_CaveSand" "Ground079S_2K-JPG_Color.jpg" "Ground079S_2K-JPG_NormalDX.jpg"
	local matWall = makeStageMat "M_CaveWall" "Rock061_2K-JPG_Color.jpg" "Rock061_2K-JPG_NormalDX.jpg"
	local matCeil = makeStageMat "M_CaveCeiling" "Rock060_2K-JPG_Color.jpg" "Rock060_2K-JPG_NormalDX.jpg"
	local matWood = makeStageMat "M_Wood" "T_Wood.png" ""

	local floorObj = buildFloor "Floor_Stage2" matSand matWall
	local pillars = #(#([-600, 450], 150), #([350, 600], 130), #([2600, 280], 100))
	local mounds = #(#([-900, -600], 100, 180), #([-1700, 2250], 90, 160), #([500, -2300], 110, 200), #([3200, 350], 90, 170), #([2400, 1900], 80, 150))
	local shellObj = buildShell "Wall_Stage2" matWall matCeil pillars 30 mounds
	local doorObj = makeDoor "Gate_Stage2" doorRaw 460 matWood

	local root = Dummy name:"Stage2" pos:[0,0,0] boxsize:[200,200,200]
	for o in #(floorObj, shellObj, doorObj) do o.parent = root
	addStagePoint "PlayerStartDive" playerStartRaw 5 root
	addStagePoint "StageBack" stageBackRaw 0 root
	addStagePoint "BossDoor" bossDoorRaw 0 root

	local lightData = #(
		#("Light_Lamp", [-2800, -100], 220),
		#("Light_Lamp", [-1900, -200], 220),
		#("Light_LampRed", [-1000, -100], 260),
		#("Light_LampRed", [0, 300], 300),
		#("Light_LampRed", [700, -150], 280),
		#("Light_Lamp", [-1200, 1150], 220),
		#("Light_LampRed", [-1500, 1950], 240),
		#("Light_Lamp", [180, -1300], 220),
		#("Light_LampRed", [300, -2000], 240),
		#("Light_Lamp", [1150, 1100], 220),
		#("Light_LampRed", [1500, 1700], 260),
		#("Light_Lamp", [1800, 0], 220),
		#("Light_LampRed", [2850, -150], 260),
		#("Light_Lamp", [3650, 0], 200)
	)
	addStageLights lightData root

	local propClusters = #(
		#([-3000, -20], #(#("Prop_SandbagStraight", 0, 0, 70))),
		#([-2950, -600], #(#("Prop_Crate", 0, 0, 15), #("Prop_WoodBarrel", 95, 40, 0), #("Prop_RifleLean", -15, 48, 180), #("Prop_Stool", -85, 75, 30), #("Prop_Bucket", -100, -20, 0), #("Prop_JerrycanGreen", 45, -65, 25))),
		#([-180, 760], #(#("Prop_FirePit", 0, 0, 30), #("Campfire", 0, 0, 0), #("Prop_BrassPot", -80, -40, 15), #("Prop_EnamelPot", 70, -75, 200), #("Prop_Branches", -200, -60, 70), #("Prop_Basket", 35, 225, 10))),
		#([-180, 760], #(#("Prop_Rug", 175, 40, 95), #("Prop_Bedroll", 240, 100, 82, 2), #("Prop_Rug", -60, 175, -20), #("Prop_Blanket", 120, -150, -35), #("Prop_Stool", -150, 95, 18), #("Prop_Stool", 30, -180, 12), #("Prop_Stool", -125, -140, -40), #("Prop_Rifle", 180, 40, 60, 6), #("Prop_SaberLean", -125, -110, 180))),
		#([-20, 1000], #(#("Prop_Shelf", -40, 45, "wall"), #("Prop_Shelf", 65, 30, "wall"), #("Prop_CeramicPot", -140, 20, 0), #("Prop_CeramicPot", -175, -35, 0), #("Prop_Table", 40, -90, -6), #("Prop_EnamelPot", 55, -90, 40, 53), #("Prop_Saber", 22, -96, 95, 53), #("Prop_Basket", 150, -40, 15), #("Prop_WoodBarrel", 165, 45, 0))),
		#([-1900, 2100], #(#("Prop_Cloth", -110, 140, "wall"), #("Prop_Rug", 10, 30, 40), #("Prop_Bedroll", -60, 40, 40, 2), #("Prop_Bedroll", 30, 110, 58, 2), #("Prop_Blanket", -30, -70, 20), #("Prop_Blanket", 90, 30, -15, 2), #("Prop_Basket", -150, -40, 0), #("Prop_Bucket", 60, -90, 0), #("Prop_RifleLean", -60, 160, "wall"), #("Prop_RifleLean", 20, 175, "wall"), #("Prop_Saber", -20, -60, 35, 8))),
		#([-1050, 1850], #(#("Prop_Bedroll", 95, -70, -75), #("Prop_Bedroll", 105, 95, -100), #("Prop_Blanket", 20, 10, -60), #("Prop_Basket", -90, 60, 0), #("Prop_Rifle", 60, 10, -30, 3))),
		#([920, -690], #(#("Prop_MilitaryCrate", 57, -57, -135), #("Prop_MilitaryCrate", 60, -52, -128, 46), #("Prop_Rifle", 60, -55, -60, 92), #("Prop_RifleLean", -7, -42, -135), #("Prop_RifleLean", 21, -14, -140), #("Prop_SaberLean", 48, 8, -130), #("Prop_AmmoBox", 88, 32, -100), #("Prop_AmmoCrate", -85, -71, -150))),
		#([-330, -1780], #(#("Prop_WoodBarrel", -60, 110, 0), #("Prop_RifleLean", -60, 160, 180), #("Prop_WoodBarrel", 25, 125, 0), #("Prop_CeramicPot", -130, 70, 0), #("Prop_CeramicPot", -105, 15, 0), #("Prop_Basket", 60, 40, 30), #("Prop_Basket", 105, 90, -20), #("Prop_Crate", -25, -30, 32), #("Prop_Bucket", -175, -60, 0))),
		#([-600, -150], #(#("Prop_MilitaryCrate", 0, 0, 20), #("Prop_MilitaryCrate", 4, 2, 25, 46), #("Prop_AmmoBox", 10, 0, 40, 92))),
		#([-250, -650], #(#("Prop_SandbagCorner", 0, 0, 45))),
		#([400, 150], #(#("Prop_Crate", 0, 0, 10), #("Prop_Drum", 110, 30, 0))),
		#([-1100, 650], #(#("Prop_SandbagStraight", 0, 0, 0), #("Prop_Crate", 170, 0, 25))),
		#([-1850, 1850], #(#("Prop_Crate", 0, 0, 10), #("Prop_WoodBarrel", 100, 60, 0))),
		#([-1150, 2150], #(#("Prop_SandbagRound", 0, 0, 180))),
		#([-350, -2150], #(#("Prop_UAZ", 0, 0, 20), #("Prop_JerrycanGreen", 230, 60, 15), #("Prop_JerrycanRed", 240, 10, -40))),
		#([650, -1850], #(#("Prop_MilitaryCrate", 0, 0, 0), #("Prop_MilitaryCrate", 2, 3, 4, 46), #("Prop_AmmoCrate", 0, 80, 180), #("Prop_HandTruck", 110, 70, 200))),
		#([700, -2300], #(#("Prop_Drum", 0, 0, 0), #("Prop_DrumRusty", 65, 25, 30))),
		#([1450, 2050], #(#("Prop_SandbagStraight", 0, 0, 30), #("Prop_Crate", -40, 110, 20))),
		#([2100, 1700], #(#("Prop_MilitaryCrate", 0, 0, 90), #("Prop_HandTruck", 80, -70, 30))),
		#([2030, 40], #(#("Prop_SandbagRound", 0, 0, -90))),
		#([2800, 450], #(#("Prop_SandbagStraight", 0, 0, 0))),
		#([2650, -420], #(#("Prop_SandbagStraight", 0, 0, 90), #("Prop_SandbagStraight", 3, 2, 92, 48), #("Prop_SandbagStraight", -2, 1, 88, 96), #("Prop_MilitaryCrate", 95, -60, 75), #("Prop_MilitaryCrate", 90, -55, 62, 46), #("Prop_AmmoBox", 92, -62, 15, 92), #("Prop_Rifle", 98, -50, 70, 93), #("Prop_RifleLean", 95, -10, 180), #("Prop_AmmoCrate", 110, 70, 100))),
		#([3350, 250], #(#("Prop_AmmoCrate", 0, 0, -90), #("Prop_AmmoBox", 60, -50, 30)))
	)
	local propPoints = addPropClusters propClusters root

	local rep = createFile (projDir + "MaxData\\stage2_report.txt")
	writeStageMap rep 100.0
	writeClearance rep "start" playerStartRaw
	writeClearance rep "bossDoor" bossDoorRaw
	for d in lightData do writeClearance rep d[1] d[2]
	writePropReport rep lightData propClusters propPoints
	local minNormalZ = 1.0
	for f = 1 to (polyop.getNumFaces floorObj) do minNormalZ = amin minNormalZ (polyop.getFaceNormal floorObj f).z
	format "tunnel mouth [-3900,-300] floor world z: % ceil world z: %\n" ((floorHeight -3900.0 -300.0) * G_SCALE) ((ceilHeight -3900.0 -300.0) * G_SCALE) to:rep
	format "corridor mouth [-3900,-780] floor world z: % ceil world z: %\n" ((floorHeight -3900.0 -780.0) * G_SCALE) ((ceilHeight -3900.0 -780.0) * G_SCALE) to:rep
	format "Floor steepest: % deg\n" (acos minNormalZ) to:rep
	format "Floor faces: % Wall faces: %\n" (polyop.getNumFaces floorObj) (polyop.getNumFaces shellObj) to:rep
	saveMaxFile outFile quiet:true
	format "Saved: %\n" outFile to:rep
	close rep
)
