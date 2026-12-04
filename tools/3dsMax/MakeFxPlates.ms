(
	resetMaxFile #noPrompt
	units.SystemType = #Centimeters
	units.DisplayType = #Metric
	units.MetricType = #Centimeters

	local scriptDir = getFilenamePath (getThisScriptFilename())
	local projDir = pathConfig.normalizePath (scriptDir + "..\\..\\")
	local texDir = projDir + "MaxData\\textures\\effects\\"
	local outFile = projDir + "MaxData\\FxPlates.max"
	local fxFile = "C:\\my\\02_Git\\01_k2Engine\\GameTemplate\\tools\\3dsMaxShader\\k2EngineShader.fx"

	local plates = #(
		#("FxFireball", "FX_Fireball.png"),
		#("FxSmoke", "FX_Smoke.png"),
		#("FxRing", "FX_Ring.png"),
		#("FxScorch", "FX_Scorch.png")
	)
	for i = 1 to plates.count do
	(
		local m = DirectX_9_Shader name:("M_" + plates[i][1])
		m.effectFile = fxFile
		m.g_albedo = openBitmap (texDir + plates[i][2])
		local board = Plane name:plates[i][1] length:20 width:20 lengthsegs:1 widthsegs:1 pos:[0, 0, 0] mapcoords:true
		rotate board (angleAxis 90 [1, 0, 0])
		resetXForm board
		convertToPoly board
		board.pivot = [0, 0, 0]
		board.material = m
	)
	saveMaxFile outFile quiet:true
)
