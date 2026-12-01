(
	resetMaxFile #noPrompt
	units.SystemType = #Centimeters
	units.DisplayType = #Metric
	units.MetricType = #Centimeters

	local scriptDir = getFilenamePath (getThisScriptFilename())
	local projDir = pathConfig.normalizePath (scriptDir + "..\\..\\")
	local texDir = projDir + "MaxData\\textures\\props\\"
	local fxFile = "C:\\my\\02_Git\\01_k2Engine\\GameTemplate\\tools\\3dsMaxShader\\k2EngineShader.fx"
	local outFile = projDir + "MaxData\\ShieldKey.max"

	fn makeShader matName texPath fxFile =
	(
		local m = DirectX_9_Shader name:matName
		m.effectFile = fxFile
		m.g_albedo = openBitmap texPath
		m.g_useNormalMap = false
		m.g_useMetallicSmoothMap = false
		m
	)

	fn finishObject o uvSize mat =
	(
		addModifier o (Uvwmap maptype:4 length:uvSize width:uvSize height:uvSize)
		convertToPoly o
		o.pivot = [0, 0, 0]
		resetXForm o
		convertToPoly o
		polyop.setFaceMatID o #all 1
		o.material = mat
		o
	)

	local shieldWidth = 62.0
	local shieldHeight = 112.0
	local shieldThickness = 2.4
	local shieldCorner = 10.0
	local foldX = 18.0
	local foldAngle = 30.0
	local windowZ = 80.0

	local outline = Rectangle width:shieldWidth length:shieldHeight cornerRadius:shieldCorner pos:[0, 0, 0]
	outline.steps = 8
	addModifier outline (Extrude amount:shieldThickness segs:1 capStart:true capEnd:true)
	local plate = convertToPoly outline
	plate.name = "Prop_RiotShield"
	polyop.slice plate #all (ray [foldX, 0, 0] [1, 0, 0])
	polyop.slice plate #all (ray [-foldX, 0, 0] [1, 0, 0])
	for v = 1 to (polyop.getNumVerts plate) do
	(
		local p = polyop.getVert plate v
		local x = p.x
		local back = p.z
		local d = (abs x) - foldX
		if d > 0.001 then
		(
			x = (if x > 0 then 1.0 else -1.0) * (foldX + d * (cos foldAngle))
			back += d * (sin foldAngle)
		)
		polyop.setVert plate v [-x, back, p.y + shieldHeight * 0.5]
	)
	addModifier plate (Uvwmap maptype:0 length:shieldHeight width:shieldWidth height:shieldHeight axis:1)
	convertToPoly plate
	polyop.setFaceMatID plate #all 1

	fn attachPart target part matID uvSize =
	(
		addModifier part (Uvwmap maptype:4 length:uvSize width:uvSize height:uvSize)
		convertToPoly part
		polyop.setFaceMatID part #all matID
		polyop.attach target part
	)

	local t = shieldThickness
	attachPart plate (Box width:31 length:1.4 height:15 pos:[0, -0.7, windowZ]) 3 20
	attachPart plate (Box width:24 length:0.5 height:9 pos:[0, -1.6, windowZ + 3]) 2 24
	attachPart plate (Box width:31 length:1.4 height:15 pos:[0, t + 0.7, windowZ]) 3 20
	attachPart plate (Box width:24 length:0.5 height:9 pos:[0, t + 1.6, windowZ + 3]) 2 24
	attachPart plate (Box width:22 length:1.0 height:24 pos:[0, t + 0.5, 42]) 3 20
	attachPart plate (Box width:4 length:5 height:3 pos:[0, t + 3.0, 45]) 3 10
	attachPart plate (Box width:4 length:5 height:3 pos:[0, t + 3.0, 60]) 3 10
	attachPart plate (Cylinder radius:1.6 height:18 sides:10 pos:[0, t + 6.0, 44]) 3 10
	attachPart plate (Box width:16 length:2.5 height:7 pos:[0, t + 1.7, 68]) 3 12

	plate.pivot = [0, 0, 0]
	resetXForm plate
	convertToPoly plate
	local shieldMat = Multimaterial numsubs:3 name:"M_PropRiotShield"
	shieldMat.materialList[1] = makeShader "M_PropRiotShield_Body" (texDir + "Prop_RiotShield.png") fxFile
	shieldMat.materialList[2] = makeShader "M_PropRiotShield_Glass" (texDir + "Prop_ShieldGlass.png") fxFile
	shieldMat.materialList[3] = makeShader "M_PropRiotShield_Metal" (texDir + "Prop_ShieldMetal.png") fxFile
	plate.material = shieldMat

	local f = createFile (projDir + "MaxData\\shield_report.txt")
	local bb = nodeGetBoundingBox plate (matrix3 1)
	format "bbox:% %\nfaces:%\n" bb[1] bb[2] (polyop.getNumFaces plate) to:f
	close f

	local keyMat = makeShader "M_PropKey" (texDir + "Prop_Key.png") fxFile
	local ring = Torus radius1:9 radius2:2.4 segs:20 sides:8 pos:[0, 0, 0]
	rotate ring (eulerAngles 90 0 0)
	move ring [0, 0, 26]
	local shaft = Cylinder radius:1.8 height:30 sides:10 pos:[0, 0, -12]
	local toothA = Box width:7 length:2.4 height:3 pos:[4.5, 0, -10]
	local toothB = Box width:5 length:2.4 height:3 pos:[3.5, 0, -4]
	local collar = Cylinder radius:3 height:3 sides:12 pos:[0, 0, 14]
	local keyObj = convertToPoly ring
	keyObj.name = "Prop_Key"
	for o in #(shaft, toothA, toothB, collar) do
	(
		convertToPoly o
		polyop.attach keyObj o
	)
	finishObject keyObj 20 keyMat

	saveMaxFile outFile quiet:true
)
