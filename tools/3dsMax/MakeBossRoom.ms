fileIn ((getFilenamePath (getThisScriptFilename())) + "StageCommon.ms")
(
	resetMaxFile #noPrompt
	units.SystemType = #Centimeters
	units.DisplayType = #Metric
	units.MetricType = #Centimeters
	seed 20261120

	local scriptDir = getFilenamePath (getThisScriptFilename())
	local projDir = pathConfig.normalizePath (scriptDir + "..\\..\\")
	global g_texDir = projDir + "MaxData\\textures\\"
	local outFile = projDir + "MaxData\\BossRoom.max"
	global g_fxFile = "C:\\my\\02_Git\\01_k2Engine\\GameTemplate\\tools\\3dsMaxShader\\k2EngineShader.fx"

	global G_GRID_MIN = [-2100, -1700]
	global G_GRID_MAX = [1700, 1700]
	global G_GRID_STEP = 56.0
	global G_SCALE = 1.071
	global G_MAX_HEIGHT = 1000.0
	global G_FALLOFF = 300.0
	global G_OUTSIDE_DEPTH = -250.0
	global G_NOISE_SEED = 23.9
	global G_TUNNEL_HALF_WIDTH = 95.0
	global G_TUNNEL_HEIGHT = 135.0
	global G_CLIFF_NORMAL_Z = 0.55
	global G_PLATEAU_HEADROOM = 380.0

	global g_caveEllipses = #(
		#([0, 0], [1250, 1150])
	)
	global g_caveCapsules = #(
		#([-1850, 0], [-1100, 0], 230)
	)
	global g_diveTunnels = #()
	global g_plateaus = #()
	local playerStartRaw = [-1550, 0]
	local bossStartRaw = [450, 0]
	local doorRaw = [-1830, 0]

	local matSand = makeStageMat "M_CaveSand" "Ground079S_2K-JPG_Color.jpg" "Ground079S_2K-JPG_NormalDX.jpg"
	local matWall = makeStageMat "M_CaveWall" "Rock061_2K-JPG_Color.jpg" "Rock061_2K-JPG_NormalDX.jpg"
	local matCeil = makeStageMat "M_CaveCeiling" "Rock060_2K-JPG_Color.jpg" "Rock060_2K-JPG_NormalDX.jpg"
	local matWood = makeStageMat "M_GateBeam" "props\\GateBeam.png" ""
	local gateRecess = 30.0
	local gatePost = 28.0
	local headwallEmbed = 80.0

	local floorObj = buildFloor "Floor_BossRoom" matSand matWall
	local pillars = #(#([-450, 480], 120), #([-450, -480], 120), #([500, 620], 110), #([500, -620], 110), #([0, 880], 100), #([0, -880], 100))
	local mounds = #(#([-750, 0], 110, 150), #([100, 300], 90, 130), #([100, -300], 90, 130), #([850, 0], 100, 140))
	local shellObj = buildShell "Wall_BossRoom" matWall matCeil pillars 12 mounds
	fn setBeamUV b =
	(
		local bmin = [1e9, 1e9, 1e9]
		local bmax = [-1e9, -1e9, -1e9]
		for i = 1 to (polyop.getNumVerts b) do
		(
			local p = polyop.getVert b i
			for k = 1 to 3 do (bmin[k] = amin bmin[k] p[k]; bmax[k] = amax bmax[k] p[k])
		)
		local ext = bmax - bmin
		local ax = if ext.x >= ext.y and ext.x >= ext.z then 1 else if ext.y >= ext.z then 2 else 3
		local nf = polyop.getNumFaces b
		polyop.setMapSupport b 1 true
		local mv = 0
		local total = 0
		for f = 1 to nf do total += (polyop.getFaceDeg b f)
		polyop.setNumMapVerts b 1 total
		for f = 1 to nf do
		(
			local n = polyop.getFaceNormal b f
			local na = if (abs n.x) > 0.5 then 1 else if (abs n.y) > 0.5 then 2 else 3
			local ua = if na != ax then ax else (if ax == 3 then 1 else 3)
			local va = 6 - na - ua
			local ids = #()
			for v in (polyop.getFaceVerts b f) do
			(
				local p = polyop.getVert b v
				mv += 1
				polyop.setMapVert b 1 mv [(p[ua] - bmin[ua]) / ext[ua], (p[va] - bmin[va]) / ext[va], 0]
				append ids mv
			)
			polyop.setMapFace b 1 f ids
		)
	)
	fn makeGateBlock x0 x1 y0 y1 z0 z1 matId uvSize =
	(
		local b = Box width:(x1 - x0) length:(y1 - y0) height:(z1 - z0) pos:[(x0 + x1) * 0.5, (y0 + y1) * 0.5, z0]
		addModifier b (Uvwmap maptype:4 length:uvSize width:uvSize height:uvSize)
		convertToPoly b
		resetXForm b
		convertToPoly b
		polyop.setFaceMatID b #all matId
		if matId == 3 do setBeamUV b
		b
	)
	local matGateBody = makeStageMat "M_BossGate" "props\\BossGate_Photo.jpg" ""
	local before = objects as array
	importFile ((systemTools.getEnvVariable "USERPROFILE") + "\\Downloads\\WoodenGate001.fbx") #noPrompt using:FBXIMP
	local doorObj = (for o in objects where (findItem before o) == 0 and superclassof o == GeometryClass collect o)[1]
	doorObj.name = "Gate_BossRoom"
	doorObj.parent = undefined
	bakeAtOrigin doorObj
	local srcBox = nodeGetBoundingBox doorObj (matrix3 1)
	local srcSize = srcBox[2] - srcBox[1]
	local gateScale = 0.85
	local gateX = doorRaw.x * G_SCALE
	local gateY = doorRaw.y * G_SCALE
	local floorZ = (floorHeight doorRaw.x doorRaw.y) * G_SCALE
	local doorBottom = floorZ - 4.0
	local doorHalf = srcSize.y * gateScale * 0.5
	local doorTop = doorBottom + srcSize.z * gateScale
	local srcBase = [(srcBox[1].x + srcBox[2].x) * 0.5, (srcBox[1].y + srcBox[2].y) * 0.5, srcBox[1].z]
	for v = 1 to (polyop.getNumVerts doorObj) do
	(
		local q = (polyop.getVert doorObj v) - srcBase
		polyop.setVert doorObj v ([-q.x, -q.y, q.z] * gateScale + [gateX, gateY, doorBottom])
	)
	polyop.setFaceMatID doorObj #all 1
	local halfRaw = 0.0
	while (caveSDF doorRaw.x (doorRaw.y + halfRaw + 10.0)) > 0 do halfRaw += 10.0
	local headFront = gateX + gateRecess
	local headBack = gateX - gateRecess - 60.0
	local wallSide = halfRaw * G_SCALE + headwallEmbed
	local wallTop = (ceilHeight doorRaw.x doorRaw.y) * G_SCALE + headwallEmbed
	local postHalf = doorHalf + gatePost
	local lintelHalf = postHalf + 30.0
	local gateParts = #(
		makeGateBlock headBack headFront (gateY + doorHalf) (gateY + wallSide) (floorZ - 30.0) wallTop 2 350.0,
		makeGateBlock headBack headFront (gateY - wallSide) (gateY - doorHalf) (floorZ - 30.0) wallTop 2 350.0,
		makeGateBlock headBack headFront (gateY - doorHalf) (gateY + doorHalf) doorTop wallTop 2 350.0,
		makeGateBlock (headFront - 4.0) (headFront + 30.0) (gateY + doorHalf - 4.0) (gateY + postHalf) (floorZ - 20.0) (doorTop + 4.0) 3 120.0,
		makeGateBlock (headFront - 4.0) (headFront + 30.0) (gateY - postHalf) (gateY - doorHalf + 4.0) (floorZ - 20.0) (doorTop + 4.0) 3 120.0,
		makeGateBlock (headFront - 4.0) (headFront + 36.0) (gateY - lintelHalf) (gateY + lintelHalf) (doorTop + 4.0) (doorTop + 40.0) 3 120.0
	)
	for b in gateParts do polyop.attach doorObj b
	local matGate = Multimaterial name:"M_Gate_BossRoom" numsubs:3
	matGate[1] = matGateBody
	matGate[2] = matWall
	matGate[3] = matWood
	doorObj.material = matGate

	local root = Dummy name:"BossRoom" pos:[0,0,0] boxsize:[200,200,200]
	for o in #(floorObj, shellObj, doorObj) do o.parent = root
	addStagePoint "PlayerStart" playerStartRaw 60 root
	addStagePoint "BossStart" bossStartRaw 0 root

	local lightData = #(
		#("Light_Lamp", [-1450, 0], 220),
		#("Light_LampRed", [-700, 600], 320),
		#("Light_LampRed", [-700, -600], 320),
		#("Light_LampRed", [300, 850], 320),
		#("Light_LampRed", [300, -850], 320),
		#("Light_LampRed", [950, 0], 320),
		#("Light_Lamp", [0, 0], 450)
	)
	addStageLights lightData root

	local propClusters = #(
		#([-1000, 350], #(#("Prop_SandbagStraight", 0, 0, 0), #("Prop_SandbagStraight", 0, 0, 0, 48))),
		#([-1000, -350], #(#("Prop_SandbagStraight", 0, 0, 0), #("Prop_SandbagStraight", 0, 0, 0, 48))),
		#([-250, 650], #(#("Prop_MilitaryCrate", 0, 0, 80), #("Prop_MilitaryCrate", 3, 2, 85, 46))),
		#([-250, -650], #(#("Prop_MilitaryCrate", 0, 0, 100), #("Prop_MilitaryCrate", 3, 2, 95, 46))),
		#([800, 500], #(#("Prop_Crate", 0, 0, 20), #("Prop_Drum", 110, -20, 0))),
		#([800, -500], #(#("Prop_AmmoCrate", 0, 0, 30), #("Prop_Crate", 100, 40, -15))),
		#([-1050, -170], #(#("Prop_HandTruck", 0, 0, 120), #("Prop_AmmoBox", 70, 30, 20)))
	)
	local propPoints = addPropClusters propClusters root

	local rep = createFile (projDir + "MaxData\\bossroom_report.txt")
	writeStageMap rep 100.0
	writeClearance rep "start" playerStartRaw
	writeClearance rep "boss" bossStartRaw
	writeClearance rep "center" [0, 0]
	writeClearance rep "edge" [900, 600]
	writeClearance rep "door" doorRaw
	format "gate: scale % size % doorHalf % doorHeight % halfRaw % wallTop % front % back %\n" gateScale srcSize doorHalf (doorTop - floorZ) halfRaw wallTop headFront headBack to:rep
	for d in lightData do writeClearance rep d[1] d[2]
	writePropReport rep lightData propClusters propPoints
	format "Floor faces: % Wall faces: %\n" (polyop.getNumFaces floorObj) (polyop.getNumFaces shellObj) to:rep
	saveMaxFile outFile quiet:true
	format "Saved: %\n" outFile to:rep
	close rep
)
