(
	resetMaxFile #noPrompt
	units.SystemType = #Centimeters
	units.DisplayType = #Metric
	units.MetricType = #Centimeters

	local scriptDir = getFilenamePath (getThisScriptFilename())
	local projDir = pathConfig.normalizePath (scriptDir + "..\\..\\")
	local texDir = projDir + "MaxData\\textures\\effects\\"
	local outFile = projDir + "MaxData\\Campfire.max"
	local fxFile = "C:\\my\\02_Git\\01_k2Engine\\GameTemplate\\tools\\3dsMaxShader\\k2EngineShader.fx"
	local emberRadius = 46.0
	local emberHeight = 11.0
	local emberRim = -7.0
	seed 11

	fn makeMat matName texPath fxFile =
	(
		local m = DirectX_9_Shader name:matName
		m.effectFile = fxFile
		m.g_albedo = openBitmap texPath
		m.g_useNormalMap = false
		m.g_useMetallicSmoothMap = false
		m
	)

	fn makeLog foot tip logRadius =
	(
		local axis = normalize (tip - foot)
		local o = Cylinder radius:logRadius height:(distance foot tip) heightsegs:6 capsegs:1 sides:11 smooth:true mapcoords:true
		convertToPoly o
		local bend = random 0.0 360.0
		local phase = random 0.0 360.0
		for v = 1 to (polyop.getNumVerts o) do
		(
			local p = polyop.getVert o v
			local rate = p.z / (distance foot tip)
			local angle = atan2 p.y p.x
			local bump = 1.0 + 0.09 * sin(angle * 3.0 + phase + rate * 140.0) + 0.06 * sin(angle * 2.0 - rate * 320.0)
			local taper = 1.0 - rate * 0.22
			local shift = sin(rate * 180.0) * 2.2
			polyop.setVert o v [p.x * bump * taper + shift * cos bend, p.y * bump * taper + shift * sin bend, p.z]
		)
		o.transform = (matrixFromNormal axis) * (transMatrix foot)
		resetXForm o
		convertToPoly o
		o.pivot = [0, 0, 0]
		o
	)

	local matLog = makeMat "M_CampLog" (texDir + "FX_CampLog.png") fxFile
	local matEmber = makeMat "M_CampEmber" (texDir + "FX_CampEmber.png") fxFile

	local logs = undefined
	local standing = #([12, 41, 6.0], [78, 43, 5.2], [143, 40, 6.4], [214, 42, 5.4], [287, 41, 6.1])
	for s in standing do
	(
		local foot = [cos s.x * s.y, sin s.x * s.y, 1.0]
		local tip = [cos (s.x + 180.0) * 7.0, sin (s.x + 180.0) * 7.0, 50.0 + (random -4.0 5.0)]
		local o = makeLog foot tip s.z
		if logs == undefined then logs = o else polyop.attach logs o
	)
	local lying = #(#([-44, -10, 7], [22, 14, 12], 6.0), #([38, -22, 7], [-20, 20, 13], 5.5))
	for l in lying do polyop.attach logs (makeLog l[1] l[2] l[3])
	logs.name = "CampfireLogs"
	logs.material = matLog

	local bed = Plane name:"CampfireEmbers" length:(emberRadius * 2.0) width:(emberRadius * 2.0) lengthsegs:22 widthsegs:22 pos:[0, 0, 0] mapcoords:true
	convertToPoly bed
	local outside = #{}
	for v = 1 to (polyop.getNumVerts bed) do
	(
		local p = polyop.getVert bed v
		local r = (length [p.x, p.y, 0]) / emberRadius
		if r > 1.02 then append outside v
		local h = emberRim + (emberHeight - emberRim) * (1.0 - r * r) + (random -1.6 1.6)
		polyop.setVert bed v [p.x, p.y, h]
	)
	polyop.deleteVerts bed outside
	bed.pivot = [0, 0, 0]
	bed.material = matEmber

	saveMaxFile outFile quiet:true
)