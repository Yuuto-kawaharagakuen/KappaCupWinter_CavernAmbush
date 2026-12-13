(
	resetMaxFile #noPrompt
	units.SystemType = #Centimeters
	units.DisplayType = #Metric
	units.MetricType = #Centimeters
	seed 20261027

	global G_DRAPE_PROPS
	global buildDrapeMesh
	global seatHeight
	local scriptDir = getFilenamePath (getThisScriptFilename())
	filein (scriptDir + "DrapeCommon.ms")
	local projDir = pathConfig.normalizePath (scriptDir + "..\\..\\")
	global g_texDir = projDir + "MaxData\\textures\\"
	local outFile = projDir + "MaxData\\Stage1.max"
	global g_fxFile = "C:\\my\\02_Git\\01_k2Engine\\GameTemplate\\tools\\3dsMaxShader\\k2EngineShader.fx"

	global G_GRID_MIN = [-4400, -1800]
	global G_GRID_MAX = [4700, 1600]
	global G_GRID_STEP = 56.0
	global G_SCALE = 1.071
	global G_MAX_HEIGHT = 650.0
	global G_FALLOFF = 450.0
	global G_OUTSIDE_DEPTH = -250.0

	global g_caveEllipses = #(
		#([-2750, -150], [800, 700]),
		#([-200, 150], [1400, 1000]),
		#([2550, 0], [900, 800])
	)
	global g_caveCapsules = #(
		#([-2200, -150], [-1300, 100], 450),
		#([1000, 50], [1800, 0], 450),
		#([-3250, -500], [-3500, -1250], 210),
		#([-3500, -1250], [-4000, -1250], 210),
		#([-4000, -1250], [-4800, -1250], 250)
	)
	global G_TUNNEL_HALF_WIDTH = 95.0
	global G_TUNNEL_HEIGHT = 135.0
	global G_GATE_WIDTH = 260.0
	global G_GATE_HEIGHT = 340.0
	global G_GATE_RECESS = 10.0
	global g_gateAlcove = #(3250.0, 3480.0, 0.0, 185.0)
	global G_ALCOVE_CEIL = 413.5
	global G_ALCOVE_CEIL_EDGE = 360.0
	global G_ALCOVE_SIDE_NOISE = 14.0
	global G_ALCOVE_FLOOR_BLEND = 80.0
	global G_PORTAL_FACE_X = 3400.0
	global G_PORTAL_FACE_HALF = 650.0
	global G_PORTAL_FACE_STEEP = 3.0
	global G_SHELL_THICKNESS = 40.0
	global G_HEADWALL_MARGIN = 110.0
	global G_HEADWALL_BACK = 75.0
	global G_HEADWALL_EMBED = 70.0
	global g_diveTunnels = #(
		#([-3380, -900], [-2600, -1100], [-1650, -480]),
		#([-1750, 380], [-1450, 950], [-950, 950]),
		#([700, 750], [1400, 750], [2150, 600]),
		#([400, -650], [1400, -700], [2100, -600]),
		#([3150, 420], [3750, 420]),
		#([3750, 420], [3950, 800], [4150, 950]),
		#([3750, 420], [4050, 680]),
		#([3750, 420], [4150, 420], [4500, 480], [4700, 480])
	)
	global g_gateCorridor = #(#([3440, 0], [4760, 0]), 170.0, 0.0, 400.0, 340.0)
	global g_stageExit = [4500, 480]
	global G_PROP_SCALE_MIN = 0.8
	global G_PROP_SCALE_MAX = 1.25
	global g_playerStart = [-3950, -1250]

	fn segDist p a b =
	(
		local ab = b - a
		local ap = p - a
		local t = (ap.x * ab.x + ap.y * ab.y) / (ab.x * ab.x + ab.y * ab.y)
		t = amax 0.0 (amin 1.0 t)
		length (p - (a + ab * t))
	)

	fn caveSDF x y =
	(
		local p = [x, y]
		local d = -1e9
		for e in g_caveEllipses do
		(
			local c = e[1]
			local r = e[2]
			local q = sqrt (((x - c.x) / r.x) ^ 2 + ((y - c.y) / r.y) ^ 2)
			d = amax d ((1.0 - q) * (amin r.x r.y))
		)
		for c in g_caveCapsules do
		(
			d = amax d (c[3] - (segDist p c[1] c[2]))
		)
		d += (noise3 [x / 700.0, y / 700.0, 0.5]) * 110.0
		d += (noise3 [x / 180.0, y / 180.0, 3.3]) * 30.0
		d
	)

	fn tunnelSDF x y =
	(
		local p = [x, y]
		local d = -1e9
		for t in g_diveTunnels do
		(
			for i = 1 to (t.count - 1) do d = amax d (G_TUNNEL_HALF_WIDTH - (segDist p t[i] t[i + 1]))
		)
		d
	)

	fn corridorSDF x y =
	(
		local pts = g_gateCorridor[1]
		local d = 1e9
		for i = 1 to (pts.count - 1) do d = amin d (segDist [x, y] pts[i] pts[i + 1])
		g_gateCorridor[2] - d
	)

	fn corridorCeil x y =
	(
		local r = amin 1.0 ((g_gateCorridor[2] - (corridorSDF x y)) / g_gateCorridor[2])
		g_gateCorridor[3] + g_gateCorridor[5] + (g_gateCorridor[4] - g_gateCorridor[5]) * (1.0 - r * r)
	)

	fn alcoveSDF x y =
	(
		local a = g_gateAlcove
		local hw = a[4] + (noise3 [x / 90.0, 4.4, 8.2]) * G_ALCOVE_SIDE_NOISE
		amin (hw - (abs (y - a[3]))) (amin (x - a[1]) (a[2] - x))
	)

	fn alcoveCeil y =
	(
		local a = g_gateAlcove
		local r = amin 1.0 ((abs (y - a[3])) / a[4])
		G_ALCOVE_CEIL_EDGE + (G_ALCOVE_CEIL - G_ALCOVE_CEIL_EDGE) * (1.0 - r * r)
	)

	fn portalFaceX y =
	(
		local a = g_gateAlcove
		local s = 0.35 + 0.65 * (amax 0.0 (amin 1.0 (((abs (y - a[3])) - a[4]) / 250.0)))
		G_PORTAL_FACE_X + (noise3 [y / 160.0, 2.7, 6.1]) * 60.0 * s + (noise3 [y / 55.0, 7.3, 1.4]) * 15.0
	)

	fn portalFaceCap x y =
	(
		local dy = abs (y - g_gateAlcove[3])
		local w = amax 0.0 (amin 1.0 ((G_PORTAL_FACE_HALF - dy) / 150.0))
		local cap = ((portalFaceX y) - x) * G_PORTAL_FACE_STEEP + (noise3 [x / 70.0, y / 70.0, 5.9]) * 25.0
		amax G_OUTSIDE_DEPTH (cap + (1.0 - w) * 2000.0)
	)

	fn floorHeight x y =
	(
		local h = (noise3 [x / 600.0, y / 600.0, 9.1]) * 25.0 + (noise3 [x / 150.0, y / 150.0, 4.2]) * 6.0
		local a = alcoveSDF x y
		if a > -G_ALCOVE_FLOOR_BLEND do h *= 1.0 - (amin 1.0 ((a + G_ALCOVE_FLOOR_BLEND) / G_ALCOVE_FLOOR_BLEND))
		local c = corridorSDF x y
		if c > -G_ALCOVE_FLOOR_BLEND do
		(
			local b = amin 1.0 ((c + G_ALCOVE_FLOOR_BLEND) / G_ALCOVE_FLOOR_BLEND)
			h = h * (1.0 - b) + g_gateCorridor[3] * b
		)
		h
	)

	fn caveCeilHeight x y =
	(
		local d = caveSDF x y
		if d <= 0 then
		(
			amax G_OUTSIDE_DEPTH (d * 1.5)
		)
		else
		(
			local t = amin 1.0 (d / G_FALLOFF)
			local h = G_MAX_HEIGHT * (t ^ 0.35)
			h += (noise3 [x / 350.0, y / 350.0, 7.7]) * 90.0 * t
			h += (noise3 [x / 90.0, y / 90.0, 1.9]) * 15.0
			h
		)
	)

	fn ceilHeight x y =
	(
		local h = caveCeilHeight x y
		h = amin h (portalFaceCap x y)
		local t = tunnelSDF x y
		if t > 0 do h = amax h ((floorHeight x y) + G_TUNNEL_HEIGHT)
		if (alcoveSDF x y) > 0 do h = amax h (alcoveCeil y)
		if (corridorSDF x y) > 0 do h = amax h (corridorCeil x y)
		h
	)

	fn sightBlocked a b =
	(
		local n = 120
		local blocked = false
		for i = 1 to (n - 1) while not blocked do
		(
			local p = a + (b - a) * (i as float / n)
			if ((ceilHeight p.x p.y) - (floorHeight p.x p.y)) < 150.0 do blocked = true
		)
		blocked
	)

	fn makeMat matName colorFile normalFile =
	(
		local m = DirectX_9_Shader name:matName
		m.effectFile = g_fxFile
		m.g_albedo = openBitmap (g_texDir + colorFile)
		m.g_normal = openBitmap (g_texDir + normalFile)
		m.g_useNormalMap = true
		m.g_useMetallicSmoothMap = false
		m
	)

	fn bakeAtOrigin obj =
	(
		convertToPoly obj
		obj.pivot = [0,0,0]
		resetXForm obj
		convertToPoly obj
		obj
	)

	fn makeGrid nm =
	(
		local w = G_GRID_MAX.x - G_GRID_MIN.x
		local l = G_GRID_MAX.y - G_GRID_MIN.y
		local c = (G_GRID_MIN + G_GRID_MAX) * 0.5
		local o = Plane name:nm width:w length:l widthsegs:(w / G_GRID_STEP) lengthsegs:(l / G_GRID_STEP) pos:[c.x, c.y, 0]
		bakeAtOrigin o
	)

	fn scaleObj obj =
	(
		for i = 1 to (polyop.getNumVerts obj) do polyop.setVert obj i ((polyop.getVert obj i) * G_SCALE)
		obj
	)

	fn finishMesh obj uvSize =
	(
		local n = polyop.getNumFaces obj
		polyop.setFaceSmoothGroup obj #{1..n} 1
		addModifier obj (Uvwmap maptype:4 length:uvSize width:uvSize height:uvSize)
		convertToPoly obj
		obj
	)

	fn finishGroundMesh obj uvSize =
	(
		local n = polyop.getNumFaces obj
		polyop.setFaceSmoothGroup obj #{1..n} 1
		local nv = polyop.getNumVerts obj
		polyop.setMapSupport obj 1 true
		polyop.setNumMapVerts obj 1 nv
		for i = 1 to nv do
		(
			local v = polyop.getVert obj i
			polyop.setMapVert obj 1 i [v.x / uvSize, v.y / uvSize, 0]
		)
		polyop.setNumMapFaces obj 1 n
		for f = 1 to n do polyop.setMapFace obj 1 f (polyop.getFaceVerts obj f)
		obj
	)

	local matSand = makeMat "M_CaveSand" "Ground079S_2K-JPG_Color.jpg" "Ground079S_2K-JPG_NormalDX.jpg"
	local matWall = makeMat "M_CaveWall" "Rock061_2K-JPG_Color.jpg" "Rock061_2K-JPG_NormalDX.jpg"
	local matCeil = makeMat "M_CaveCeiling" "Rock060_2K-JPG_Color.jpg" "Rock060_2K-JPG_NormalDX.jpg"

	local floorObj = makeGrid "Floor_Stage1"
	local floorDist = #()
	for i = 1 to (polyop.getNumVerts floorObj) do
	(
		local v = polyop.getVert floorObj i
		append floorDist (amax (amax (amax (caveSDF v.x v.y) (tunnelSDF v.x v.y)) (alcoveSDF v.x v.y)) (corridorSDF v.x v.y))
		polyop.setVert floorObj i [v.x, v.y, floorHeight v.x v.y]
	)
	local floorDel = #{}
	for f = 1 to (polyop.getNumFaces floorObj) do
	(
		local inside = false
		for vi in (polyop.getFaceVerts floorObj f) do if floorDist[vi] > -200.0 do inside = true
		if not inside do floorDel[f] = true
	)
	polyop.deleteFaces floorObj floorDel delIsoVerts:true
	scaleObj floorObj
	finishGroundMesh floorObj 300
	floorObj.material = matSand

	local shellObj = makeGrid "Wall_Stage1"
	local shellH = #()
	for i = 1 to (polyop.getNumVerts shellObj) do
	(
		local v = polyop.getVert shellObj i
		local h = ceilHeight v.x v.y
		append shellH h
		polyop.setVert shellObj i [v.x, v.y, h]
	)
	local shellDel = #{}
	for f = 1 to (polyop.getNumFaces shellObj) do
	(
		local keep = false
		for vi in (polyop.getFaceVerts shellObj f) do if shellH[vi] > (G_OUTSIDE_DEPTH + 1.0) do keep = true
		if not keep do shellDel[f] = true
	)
	polyop.deleteFaces shellObj shellDel delIsoVerts:true
	polyop.flipNormals shellObj #{1..(polyop.getNumFaces shellObj)}

	addModifier shellObj (Shell innerAmount:40 outerAmount:0)
	convertToPoly shellObj

	local rocks = #()
	local pillarPos = #([-100, 400])
	for i = 1 to pillarPos.count do
	(
		local p = pillarPos[i]
		local r = random 140 200
		local top = (ceilHeight p.x p.y) + 120
		local o = Cylinder radius:r height:(top + 80) sides:16 heightsegs:12 capsegs:1 pos:[p.x, p.y, -80]
		addModifier o (Taper amount:-0.35 curve:1.2)
		addModifier o (Noisemodifier seed:(30 + i) scale:110 fractal:true strength:[r * 0.5, r * 0.5, 0])
		append rocks o
	)

	local placed = 0
	local tries = 0
	while placed < 26 and tries < 2000 do
	(
		tries += 1
		local px = random G_GRID_MIN.x G_GRID_MAX.x
		local py = random G_GRID_MIN.y G_GRID_MAX.y
		if (caveSDF px py) > 300.0 do
		(
			local ch = ceilHeight px py
			local h = amin (random 80 220) (ch - 320.0)
			if h > 60.0 do
			(
				local r = random 30 80
				local o = Cone radius1:r radius2:0 height:(h + 40) sides:10 heightsegs:6 pos:[px, py, ch + 40] dir:[0,0,-1]
				addModifier o (Noisemodifier seed:(100 + placed) scale:50 strength:[r * 0.35, r * 0.35, 0])
				append rocks o
				placed += 1
			)
		)
	)

	local mounds = #([-2400, 350], [-900, -450], [600, -400], [1400, 250], [2800, -350])
	for i = 1 to mounds.count do
	(
		local p = mounds[i]
		local r = random 70 120
		local h = random 120 220
		local o = Cone radius1:r radius2:(r * 0.15) height:h sides:12 heightsegs:5 pos:[p.x, p.y, -30]
		addModifier o (Noisemodifier seed:(200 + i) scale:60 strength:[r * 0.35, r * 0.35, 10])
		append rocks o
	)

	for o in rocks do
	(
		bakeAtOrigin o
		polyop.attach shellObj o
	)
	scaleObj shellObj
	for f = 1 to (polyop.getNumFaces shellObj) do
	(
		polyop.setFaceMatID shellObj f (if (polyop.getFaceNormal shellObj f).z < -0.75 then 2 else 1)
	)
	finishMesh shellObj 350
	local matShell = Multimaterial name:"M_CaveShell" numsubs:2
	matShell[1] = matWall
	matShell[2] = matCeil
	shellObj.material = matShell

	local desertMinX = -16000.0
	local desertMaxX = G_GRID_MIN.x + 20.0
	local desertMinY = -12000.0
	local desertMaxY = 9000.0
	local desertStep = 250.0
	local dw = desertMaxX - desertMinX
	local dl = desertMaxY - desertMinY
	local desertObj = Plane name:"Desert_Stage1" width:dw length:dl widthsegs:((dw / desertStep) as integer) lengthsegs:((dl / desertStep) as integer) pos:[(desertMinX + desertMaxX) * 0.5, (desertMinY + desertMaxY) * 0.5, 0]
	bakeAtOrigin desertObj
	for i = 1 to (polyop.getNumVerts desertObj) do
	(
		local v = polyop.getVert desertObj i
		local s = amax 0.0 (amin 1.0 ((G_GRID_MIN.x - v.x) / 1800.0))
		s = s * s * (3.0 - 2.0 * s)
		local dune = ((noise3 [v.x / 2600.0, v.y / 2600.0, 5.5]) + 0.6) * 280.0 + (noise3 [v.x / 900.0, v.y / 1500.0, 2.2]) * 90.0
		polyop.setVert desertObj i [v.x, v.y, (floorHeight v.x v.y) - 4.0 + dune * s]
	)
	scaleObj desertObj
	finishGroundMesh desertObj 300
	desertObj.material = matSand

	local barrier = Point name:"EntranceBarrier" pos:[(G_GRID_MIN.x + 60.0) * G_SCALE, -1250 * G_SCALE, 0] size:150 box:true cross:false

	local gateX = 2400.0
	while (caveSDF (gateX + 20.0) 0.0) > 80.0 do gateX += 20.0
	mergeMAXFile (projDir + "MaxData\\IronDoor.max") #("Prop_IronDoor") #select #noRedraw
	local gateObj = selection[1]
	clearSelection()
	gateObj.name = "Gate_Stage1"
	convertToPoly gateObj
	local gateHalfRaw = G_GATE_WIDTH * 0.5 / G_SCALE
	local gateWallX = g_gateAlcove[2]
	local alcoveEndW = g_gateAlcove[2] * G_SCALE
	local alcoveCY = g_gateAlcove[3] * G_SCALE
	local alcoveHalfW = g_gateAlcove[4] * G_SCALE
	local alcoveCeilW = G_ALCOVE_CEIL * G_SCALE
	local headFront = alcoveEndW - G_SHELL_THICKNESS * G_SCALE - G_HEADWALL_MARGIN
	local headBack = alcoveEndW + G_HEADWALL_BACK
	local doorBottom = -6.0
	local doorTop = doorBottom + G_GATE_HEIGHT
	local gateScale = G_GATE_HEIGHT / 296.475
	local gateScaleW = G_GATE_WIDTH / 201.212
	local gateBase = [headFront + G_GATE_RECESS + 29.633 * gateScale, alcoveCY, doorBottom]
	for v = 1 to (polyop.getNumVerts gateObj) do
	(
		local p = polyop.getVert gateObj v
		polyop.setVert gateObj v ([p.y * gateScale, -p.x * gateScaleW, p.z * gateScale] + gateBase)
	)
	gateObj.pivot = [0, 0, 0]
	resetXForm gateObj
	convertToPoly gateObj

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
	local wallTop = alcoveCeilW + G_HEADWALL_EMBED
	local wallSide = alcoveHalfW + G_HEADWALL_EMBED
	local doorHalf = G_GATE_WIDTH * 0.5
	local gateParts = #(
		makeGateBlock headFront headBack (alcoveCY + doorHalf) (alcoveCY + wallSide) -20.0 wallTop 2 350.0,
		makeGateBlock headFront headBack (alcoveCY - wallSide) (alcoveCY - doorHalf) -20.0 wallTop 2 350.0,
		makeGateBlock headFront headBack (alcoveCY - doorHalf) (alcoveCY + doorHalf) doorTop wallTop 2 350.0,
		makeGateBlock (headFront - 28.0) (headFront + 2.0) (alcoveCY - doorHalf - 25.0) (alcoveCY + doorHalf + 25.0) (doorTop + 2.0) (doorTop + 32.0) 3 120.0
	)
	for p in gateParts do polyop.attach gateObj p
	local matGateWood = DirectX_9_Shader name:"M_GateBeam"
	matGateWood.effectFile = g_fxFile
	matGateWood.g_albedo = openBitmap (g_texDir + "props\\GateBeam.png")
	local matGate = Multimaterial name:"M_Gate_Stage1" numsubs:3
	matGate[1] = gateObj.material
	matGate[2] = matWall
	matGate[3] = matGateWood
	gateObj.material = matGate

	local playerStart = Point name:"PlayerStart" pos:[g_playerStart.x * G_SCALE, g_playerStart.y * G_SCALE, 60] size:120 box:true cross:false

	local root = Dummy name:"Stage1" pos:[0,0,0] boxsize:[200,200,200]
	local stageExit = Point name:"StageExit" pos:[g_stageExit.x * G_SCALE, g_stageExit.y * G_SCALE, 0] size:150 box:true cross:true
	for o in #(floorObj, shellObj, gateObj, desertObj, barrier, playerStart, stageExit) do o.parent = root

	local lightData = #(
		#("Light_Daylight", [-4250, -1250], 260),
		#("Light_Lamp", [-3420, -900], 200),
		#("Light_Lamp", [-2950, -350], 200),
		#("Light_Lamp", [-2100, -150], 200),
		#("Light_Lamp", [-1450, 250], 200),
		#("Light_Lamp", [-700, -300], 200),
		#("Light_Lamp", [350, -150], 200),
		#("Light_Lamp", [1300, 150], 200),
		#("Light_Lamp", [1900, -250], 200),
		#("Light_Lamp", [2680, -150], 200),
		#("Light_Lamp", [2920, 220], 200),
		#("Light_Lamp", [3285, 30], 330)
	)
	local lightReport = #()
	for d in lightData do
	(
		local lp = d[2]
		local lz = amin ((floorHeight lp.x lp.y) + d[3]) ((ceilHeight lp.x lp.y) - 40.0)
		local l = Point name:d[1] pos:[lp.x * G_SCALE, lp.y * G_SCALE, lz * G_SCALE] size:80 box:false cross:true
		l.parent = root
		append lightReport #(d[1], lp, caveSDF lp.x lp.y, lz - (floorHeight lp.x lp.y))
	)

	local propClusters = #(
		#([-2800, 150], #(#("Prop_Cloth", -20, 175, "wall"), #("Prop_Rug", 10, 45, 4), #("Prop_Bedroll", -110, 95, 80, 2), #("Prop_Bedroll", 95, 110, 104, 2), #("Prop_Blanket", -80, 15, 15, 2), #("Prop_Blanket", 105, -10, -22, 2), #("Prop_Basket", -205, 65, 30), #("Prop_Bucket", 200, 55, 0), #("Prop_RifleLean", -170, 150, "wall"), #("Prop_Saber", 40, 30, 70, 6))),
		#([-650, 50], #(#("Prop_Crate", 0, 0, 25), #("Prop_WoodBarrel", 125, 55, 0))),
		#([-200, 600], #(#("Prop_FirePit", 0, 0, 0), #("Campfire", 0, 0, 0), #("Prop_EnamelPot", 85, 45, 30), #("Prop_BrassPot", -95, -95, 20), #("Prop_Branches", 220, 20, 95), #("Prop_Bucket", -15, -235, 0))),
		#([-200, 600], #(#("Prop_Rug", -195, 35, 88), #("Prop_Bedroll", -255, 85, 96, 2), #("Prop_Rug", 125, 150, -40), #("Prop_Blanket", -130, -150, 31), #("Prop_Stool", -35, 175, 22), #("Prop_Stool", 55, -160, -14), #("Prop_Stool", 150, -95, 47), #("Prop_Rifle", -170, 30, 75, 6), #("Prop_RifleLean", 150, -50, 180))),
		#([-100, 960], #(#("Prop_Shelf", -65, 35, "wall"), #("Prop_Shelf", 75, 25, "wall"), #("Prop_Table", 10, -95, 4), #("Prop_BrassPot", 25, -92, 30, 53), #("Prop_Saber", -18, -100, 100, 53), #("Prop_CeramicPot", -170, -25, 0), #("Prop_CeramicPot", -210, -80, 0), #("Prop_Basket", 165, -70, 25), #("Prop_WoodBarrel", 195, 35, 0))),
		#([-450, -640], #(#("Prop_MilitaryCrate", -40, -130, 178), #("Prop_MilitaryCrate", -34, -126, 171, 46), #("Prop_MilitaryCrate", 75, -118, 187), #("Prop_RifleLean", -70, -82, 180), #("Prop_RifleLean", -15, -84, 172), #("Prop_SaberLean", 40, -78, 190), #("Prop_Rifle", 78, -115, 95, 46), #("Prop_AmmoBox", -42, -128, 160, 92))),
		#([1500, -330], #(#("Prop_Crate", -15, -95, 12), #("Prop_RifleLean", -20, -45, 170), #("Prop_Stool", 25, 15, 25), #("Prop_AmmoBox", 70, -60, 15), #("Prop_JerrycanGreen", -80, -45, -20), #("Prop_Bucket", 80, 40, 0))),
		#([2800, -480], #(#("Prop_MilitaryCrate", 40, -150, 176), #("Prop_MilitaryCrate", 48, -146, 169, 46), #("Prop_Rifle", 46, -148, 160, 93), #("Prop_RifleLean", -150, -15, 180), #("Prop_Crate", -60, -110, 168), #("Prop_Crate", -45, -5, 23), #("Prop_WoodBarrel", -150, -60, 0), #("Prop_WoodBarrel", -100, -165, 0), #("Prop_Basket", 135, -40, 20), #("Prop_CeramicPot", 175, -120, 0))),
		#([-2900, -600], #(#("Prop_SandbagStraight", 0, 0, 128), #("Prop_SandbagStraight", 4, -3, 126, 48), #("Prop_SandbagStraight", -3, 2, 131, 96), #("Prop_MilitaryCrate", -95, -95, 40), #("Prop_MilitaryCrate", -88, -90, 57, 46), #("Prop_AmmoBox", -92, -96, 20, 92), #("Prop_RifleLean", -95, -62, 180), #("Prop_AmmoCrate", -10, -165, 135), #("Prop_HandTruck", -170, -20, 70), #("Prop_Drum", 95, -70, 0), #("Prop_DrumRusty", 150, -20, 40))),
		#([-2600, 50], #(#("Prop_Crate", 0, 0, 15), #("Prop_WoodBarrel", 110, -45, 0))),
		#([-2400, -150], #(#("Prop_SandbagStraight", 10, 340, 90), #("Prop_SandbagStraight", 10, 340, 90, 48), #("Prop_SandbagRound", 30, -110, -90), #("Prop_SandbagRound", 30, -110, -90, 48), #("Prop_SandbagStraight", 0, -580, 90), #("Prop_SandbagStraight", 0, -580, 90, 48))),
		#([-1650, -150], #(#("Prop_SandbagCorner", 0, 0, 45))),
		#([-900, 700], #(#("Prop_SandbagCorner", 0, 0, -135))),
		#([100, -550], #(#("Prop_UAZ", 0, 0, 98), #("Prop_JerrycanGreen", -260, 40, 15), #("Prop_JerrycanRed", -250, -5, -60))),
		#([100, 50], #(#("Prop_Crate", 0, 0, 10), #("Prop_Crate", 30, 135, -25))),
		#([550, 420], #(#("Prop_SandbagRound", 0, 0, -90))),
		#([900, -250], #(#("Prop_SandbagStraight", 0, 0, 20))),
		#([1000, 250], #(#("Prop_Crate", 0, 0, 40), #("Prop_WoodBarrel", -115, 35, 0))),
		#([2200, 50], #(#("Prop_Crate", 0, 0, -15), #("Prop_Drum", 115, 40, 0))),
		#([2330, -380], #(#("Prop_UAZ", 0, 0, 35), #("Prop_JerrycanGreen", 123, 86, 20), #("Prop_JerrycanRed", 100, 119, -15))),
		#([2500, 100], #(#("Prop_SandbagStraight", 0, 0, 90), #("Prop_SandbagStraight", 0, 0, 90, 48))),
		#([3175, 420], #(#("Prop_MilitaryCrate", 0, 60, 90), #("Prop_MilitaryCrate", 4, -64, 88), #("Prop_MilitaryCrate", -2, 5, 93, 46), #("Prop_Machete", 0, -15, 70, 92), #("Prop_AmmoBox", 6, 45, 10, 92), #("Prop_AmmoCrate", -95, -10, -90), #("Prop_AmmoBox", -60, -78, 35), #("Prop_HandTruck", -110, 95, -60)))
	)
	local propReport = #()
	local scaledProps = #("Prop_Crate", "Prop_WoodBarrel", "Prop_Drum", "Prop_DrumRusty", "Prop_JerrycanGreen", "Prop_JerrycanRed")
	local wallGap = 62.0
	fn wallPlacement x y gap =
	(
		local e = 10.0
		for i = 1 to 6 do
		(
			local d = caveSDF x y
			local g = [(caveSDF (x + e) y) - (caveSDF (x - e) y), (caveSDF x (y + e)) - (caveSDF x (y - e))]
			if (length g) < 0.0001 do exit
			g = normalize g
			x -= g.x * (d - gap)
			y -= g.y * (d - gap)
		)
		local g = [(caveSDF (x + e) y) - (caveSDF (x - e) y), (caveSDF x (y + e)) - (caveSDF x (y - e))]
		#(x, y, (atan2 g.y g.x) + 90.0)
	)
	local drapes = #()
	seed 4242
	for cluster in propClusters do
	(
		local center = cluster[1]
		append propReport #(center, caveSDF center.x center.y)
		for item in cluster[2] do
		(
			local wx = center.x * G_SCALE + item[2]
			local wy = center.y * G_SCALE + item[3]
			local rot = item[4]
			if classOf rot == String do
			(
				local placed = wallPlacement (wx / G_SCALE) (wy / G_SCALE) wallGap
				wx = placed[1] * G_SCALE
				wy = placed[2] * G_SCALE
				rot = placed[3]
			)
			if (findItem G_DRAPE_PROPS item[1]) > 0 do
			(
				append drapes #(item[1], wx, wy, rot)
				continue
			)
			local wz = if item.count >= 5 then (floorHeight (wx / G_SCALE) (wy / G_SCALE)) * G_SCALE - 2.0 + item[5] else (seatHeight item[1] wx wy floorHeight G_SCALE) - 2.0
			local p = Point name:item[1] pos:[0, 0, 0] size:60 box:true cross:false
			if (findItem scaledProps item[1]) > 0 do
			(
				local s = random G_PROP_SCALE_MIN G_PROP_SCALE_MAX
				p.scale = [s, s, s]
			)
			rotate p (angleAxis rot [0, 0, 1])
			p.pos = [wx, wy, wz]
			p.parent = root
		)
	)
	if drapes.count > 0 do
	(
		local drapeObj = buildDrapeMesh drapes "Drape_Stage1" floorHeight G_SCALE g_texDir g_fxFile
		drapeObj.parent = root
	)

	local propPoints = for o in objects where (classOf o == Point) and (matchPattern o.name pattern:"Prop_*") collect [o.pos.x / G_SCALE, o.pos.y / G_SCALE]
	local rep = createFile (projDir + "MaxData\\stage_report.txt")
	for d in lightData where d[1] == "Light_Lamp" do
	(
		local nearest = 1e9
		for pp in propPoints do nearest = amin nearest (length (pp - d[2]))
		format "lamp % nearest prop:% caveSDF:%\n" d[2] nearest (caveSDF d[2].x d[2].y) to:rep
	)
	for r in propReport do format "prop cluster % sdf:%\n" r[1] r[2] to:rep
	for r in lightReport do format "% % sdf:% height:%\n" r[1] r[2] r[3] r[4] to:rep
	for yy = 19 to -22 by -1 do
	(
		local line = ""
		for xx = -44 to 47 do line += (if (caveSDF (xx * 100.0) (yy * 100.0)) > 0 then "#" else (if (tunnelSDF (xx * 100.0) (yy * 100.0)) > 0 then "=" else "."))
		format "%\n" line to:rep
	)
	local guardPos = [-2200, 0]
	for s in #([-3950, -1250], [-3800, -1250], [-3650, -1250], [-3500, -1250], [-3450, -1100], [-3400, -950]) do
		format "sight guard->% blocked:%\n" s (sightBlocked guardPos s) to:rep
	format "Floor faces: %\n" (polyop.getNumFaces floorObj) to:rep
	format "Wall faces: %\n" (polyop.getNumFaces shellObj) to:rep
	format "tunnel mouth [4700,480] floor world z: % ceil world z: %\n" ((floorHeight 4700.0 480.0) * G_SCALE) ((ceilHeight 4700.0 480.0) * G_SCALE) to:rep
	format "corridor mouth [4700,0] floor world z: % ceil world z: %\n" ((floorHeight 4700.0 0.0) * G_SCALE) ((ceilHeight 4700.0 0.0) * G_SCALE) to:rep
	format "Gate x: %  wall x: %  floor-ceil at gate: %  StageExit: % caveSDF:%\n" gateX gateWallX (((ceilHeight gateWallX 0.0) - (floorHeight gateWallX 0.0)) * G_SCALE) g_stageExit (caveSDF g_stageExit.x g_stageExit.y) to:rep
	local outsideY = g_gateAlcove[3] + g_gateAlcove[4] + 40.0
	for gx = 3150.0 to 3600.0 by 25.0 do
	(
		format "  gate profile x:% height(center):% height(door edge):% height(beside alcove):% floor:%\n" gx (((ceilHeight gx 0.0) - (floorHeight gx 0.0)) * G_SCALE) (((ceilHeight gx gateHalfRaw) - (floorHeight gx gateHalfRaw)) * G_SCALE) (((ceilHeight gx outsideY) - (floorHeight gx outsideY)) * G_SCALE) ((floorHeight gx 0.0) * G_SCALE) to:rep
	)
	for yy = 8 to -8 by -1 do
	(
		local line = ""
		for xx = 60 to 76 do
		(
			local px = xx * 50.0
			local py = yy * 50.0
			local h = ceilHeight px py
			line += (if (alcoveSDF px py) > 0 then "+" else (if h <= 0.0 then "X" else (if (tunnelSDF px py) > 0 then "=" else "#")))
		)
		format "  gate map y:% %\n" (yy * 50) line to:rep
	)

	saveMaxFile outFile quiet:true
	format "Saved: %\n" outFile to:rep
	close rep
)
