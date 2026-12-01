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

	local shieldMat = makeShader "M_PropRiotShield" (texDir + "Prop_RiotShield.png") fxFile
	local plate = Box name:"Prop_RiotShield" width:62 length:4 height:112 widthsegs:8 lengthsegs:1 heightsegs:6 pos:[0, 0, 0]
	addModifier plate (Bend angle:28 direction:90 axis:0)
	convertToPoly plate
	local handle = Box width:10 length:6 height:24 pos:[0, 6, 44]
	convertToPoly handle
	polyop.attach plate handle
	addModifier plate (Uvwmap maptype:0 length:112 width:62 height:112 axis:1)
	convertToPoly plate
	plate.pivot = [0, 0, 0]
	resetXForm plate
	convertToPoly plate
	polyop.setFaceMatID plate #all 1
	plate.material = shieldMat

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
