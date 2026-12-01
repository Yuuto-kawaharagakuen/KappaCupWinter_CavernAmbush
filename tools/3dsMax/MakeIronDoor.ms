(
	resetMaxFile #noPrompt
	units.SystemType = #Centimeters
	units.DisplayType = #Metric
	units.MetricType = #Centimeters

	local scriptDir = getFilenamePath (getThisScriptFilename())
	local projDir = pathConfig.normalizePath (scriptDir + "..\\..\\")
	local fbxFile = (systemTools.getEnvVariable "USERPROFILE") + "\\Downloads\\PolyHaven\\large_castle_door\\large_castle_door_1k.fbx"
	local texDir = projDir + "MaxData\\textures\\props\\"
	local fxFile = "C:\\my\\02_Git\\01_k2Engine\\GameTemplate\\tools\\3dsMaxShader\\k2EngineShader.fx"
	local outFile = projDir + "MaxData\\IronDoor.max"
	local rep = createFile (projDir + "MaxData\\irondoor_report.txt")

	fn reducePoly o percent =
	(
		local opt = ProOptimizer()
		addModifier o opt
		opt.KeepUV = true
		select o
		max modify mode
		modPanel.setCurrentObject opt
		opt.Calculate = true
		classOf o
		opt.VertexPercent = percent
		classOf o
		convertToPoly o
		clearSelection()
		o
	)

	FBXImporterSetParam "Animation" false
	FBXImporterSetParam "Skin" false
	importFile fbxFile #noPrompt using:FBXIMP

	local door = undefined
	for o in (objects as array) where superClassOf o == GeometryClass do
	(
		resetXForm o
		convertToPoly o
		if not (matchPattern o.name pattern:"*frame") do reducePoly o 50.0
		if door == undefined then door = o else polyop.attach door o
	)
	for o in (objects as array) where o != door do delete o
	door.name = "Prop_IronDoor"
	polyop.setFaceMatID door #all 1

	local bb = nodeGetBoundingBox door (matrix3 1)
	local base = [(bb[1].x + bb[2].x) * 0.5, bb[2].y, bb[1].z]
	for v = 1 to (polyop.getNumVerts door) do polyop.setVert door v ((polyop.getVert door v) - base)
	door.pivot = [0, 0, 0]

	local m = DirectX_9_Shader name:"M_PropIronDoor"
	m.effectFile = fxFile
	m.g_albedo = openBitmap (texDir + "Prop_IronDoor_diff.png")
	m.g_normal = openBitmap (texDir + "Prop_IronDoor_nor.jpg")
	m.g_useNormalMap = true
	m.g_useMetallicSmoothMap = false
	door.material = m

	bb = nodeGetBoundingBox door (matrix3 1)
	format "% size:% min:% tris:%\n" door.name (bb[2] - bb[1]) bb[1] (getTriMeshFaceCount door)[1] to:rep
	close rep
	saveMaxFile outFile quiet:true
)
