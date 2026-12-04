(
	resetMaxFile #noPrompt
	units.SystemType = #Centimeters
	units.DisplayType = #Metric
	units.MetricType = #Centimeters

	local scriptDir = getFilenamePath (getThisScriptFilename())
	local projDir = pathConfig.normalizePath (scriptDir + "..\\..\\")
	local dl = (systemTools.getEnvVariable "USERPROFILE") + "\\Downloads\\"
	local texDir = projDir + "MaxData\\textures\\captain\\"
	local outFile = projDir + "MaxData\\Rocket.max"
	local rpgFile = dl + "Sketchfab\\rpg-7-free-model\\source\\export 2.fbx"
	local fxFile = "C:\\my\\02_Git\\01_k2Engine\\GameTemplate\\tools\\3dsMaxShader\\k2EngineShader.fx"
	local rpgScale = 95.0 / 8.3196

	FBXImporterSetParam "Animation" false
	importFile rpgFile #noPrompt using:FBXIMP
	local rocket = getNodeByName "pCylinder8"
	delete (for o in objects where o != rocket collect o)
	resetXForm rocket
	convertToPoly rocket
	rocket.pivot = [0, 0, 0]
	local center = [0.5228, (rocket.min.y + rocket.max.y) * 0.5, 1.4209]
	rocket.transform = (transMatrix (-center)) * (scaleMatrix [rpgScale, rpgScale, rpgScale]) * (rotateZMatrix 180)
	resetXForm rocket
	convertToPoly rocket
	rocket.pivot = [0, 0, 0]
	rocket.name = "Rocket"
	polyop.setFaceMatID rocket #all 1

	local m = DirectX_9_Shader name:"M_Rocket"
	m.effectFile = fxFile
	m.g_albedo = openBitmap (texDir + "Rpg_Rocket_C.png")
	m.g_normal = openBitmap (texDir + "Rpg_Rocket_N.png")
	m.g_useNormalMap = true
	m.g_useMetallicSmoothMap = false
	rocket.material = m

	local rep = createFile (projDir + "MaxData\\rocket_report.txt")
	format "rocket min:% max:% faces:%\n" rocket.min rocket.max (polyop.getNumFaces rocket) to:rep
	close rep
	saveMaxFile outFile quiet:true
)
