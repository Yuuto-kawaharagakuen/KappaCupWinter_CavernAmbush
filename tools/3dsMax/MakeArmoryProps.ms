(
	resetMaxFile #noPrompt
	units.SystemType = #Centimeters
	units.DisplayType = #Metric
	units.MetricType = #Centimeters

	local scriptDir = getFilenamePath (getThisScriptFilename())
	local projDir = pathConfig.normalizePath (scriptDir + "..\\..\\")
	local phDir = (systemTools.getEnvVariable "USERPROFILE") + "\\Downloads\\PolyHaven\\"
	local texDir = projDir + "MaxData\\textures\\props\\"
	local fxFile = "C:\\my\\02_Git\\01_k2Engine\\GameTemplate\\tools\\3dsMaxShader\\k2EngineShader.fx"
	local outFile = projDir + "MaxData\\ArmoryProps.max"
	local rep = createFile (projDir + "MaxData\\armory_report.txt")

	fn makeShader matName asset texDir fxFile =
	(
		local m = DirectX_9_Shader name:matName
		m.effectFile = fxFile
		m.g_albedo = openBitmap (texDir + asset + "_diff_1k.jpg")
		m.g_normal = openBitmap (texDir + asset + "_nor_dx_1k.jpg")
		m.g_useNormalMap = true
		m.g_useMetallicSmoothMap = false
		m
	)

	fn importAsset phDir asset =
	(
		local before = objects as array
		FBXImporterSetParam "Animation" false
		FBXImporterSetParam "Skin" false
		importFile (phDir + asset + "\\" + asset + "_1k.fbx") #noPrompt using:FBXIMP
		for o in objects where (findItem before o) == 0 and superClassOf o == GeometryClass collect o
	)

	fn mergeParts parts nm =
	(
		local result = undefined
		for o in parts do
		(
			resetXForm o
			convertToPoly o
			if result == undefined then result = o else polyop.attach result o
		)
		result.name = nm
		result
	)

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

	fn normalizeProp o =
	(
		resetXForm o
		convertToPoly o
		local bb = nodeGetBoundingBox o (matrix3 1)
		local base = [(bb[1].x + bb[2].x) * 0.5, (bb[1].y + bb[2].y) * 0.5, bb[1].z]
		for v = 1 to (polyop.getNumVerts o) do polyop.setVert o v ((polyop.getVert o v) - base)
		o.pivot = [0, 0, 0]
		o
	)

	fn layDown o =
	(
		resetXForm o
		convertToPoly o
		for v = 1 to (polyop.getNumVerts o) do
		(
			local p = polyop.getVert o v
			polyop.setVert o v [p.x, -p.z, p.y]
		)
		o
	)

	fn copyAsset o tx =
	(
		local c = copy o
		convertToPoly c
		for v = 1 to (polyop.getNumVerts c) do polyop.setVert c v ((polyop.getVert c v) * tx)
		c
	)

	local keep = #()

	local ammoParts = importAsset phDir "ammo_box"
	local ammo = reducePoly (mergeParts ammoParts "Prop_AmmoBox") 35.0
	polyop.setFaceMatID ammo #all 1
	ammo.material = makeShader "M_PropAmmoBox" "ammo_box" texDir fxFile
	normalizeProp ammo
	append keep ammo

	local grenadeParts = importAsset phDir "stick_grenade"
	local grenade = reducePoly (mergeParts grenadeParts "Prop_StickGrenade") 35.0
	layDown grenade
	polyop.setFaceMatID grenade #all 1
	grenade.material = makeShader "M_PropStickGrenade" "stick_grenade" texDir fxFile
	normalizeProp grenade
	append keep grenade

	local macheteParts = importAsset phDir "machete"
	local machete = mergeParts macheteParts "Prop_Machete"
	layDown machete
	polyop.setFaceMatID machete #all 1
	machete.material = makeShader "M_PropMachete" "machete" texDir fxFile
	normalizeProp machete
	append keep machete

	local truckParts = importAsset phDir "hand_truck"
	local truck = reducePoly (mergeParts truckParts "Prop_HandTruck") 35.0
	polyop.setFaceMatID truck #all 1
	truck.material = makeShader "M_PropHandTruck" "hand_truck" texDir fxFile
	normalizeProp truck
	append keep truck

	local crateParts = importAsset phDir "wooden_military_crate"
	local crate = reducePoly (mergeParts crateParts "Prop_MilitaryCrate") 25.0
	polyop.setFaceMatID crate #all 1
	crate.material = makeShader "M_PropMilitaryCrate" "wooden_military_crate" texDir fxFile
	normalizeProp crate
	append keep crate

	local oldParts = importAsset phDir "old_military_crate"
	local openParts = #()
	for o in oldParts do
	(
		if (matchPattern o.name pattern:"*_b") then append openParts o else delete o
	)
	local ammoCrate = reducePoly (mergeParts openParts "Prop_AmmoCrate") 40.0
	polyop.setFaceMatID ammoCrate #all 1
	local bodyCenter = [50.0, 0.5, 0.0]
	for v = 1 to (polyop.getNumVerts ammoCrate) do polyop.setVert ammoCrate v ((polyop.getVert ammoCrate v) - bodyCenter)
	ammoCrate.pivot = [0, 0, 0]
	local innerFloor = 3.0
	local innerAmmo = reducePoly (copyAsset ammo 1.0) 30.0
	for i = 0 to 6 do
	(
		local c = copyAsset innerAmmo 1.0
		polyop.setFaceMatID c #all 2
		local x = -30.0 + i * 10.0
		for v = 1 to (polyop.getNumVerts c) do polyop.setVert c v ((polyop.getVert c v) + [x, 0.0, innerFloor])
		polyop.attach ammoCrate c
	)
	local grenadePos = #([-12.0, -2.0, 19.5, 25.0], [14.0, 2.0, 19.5, -20.0])
	local innerGrenade = reducePoly (copyAsset grenade 1.0) 40.0
	for gp in grenadePos do
	(
		local c = copyAsset innerGrenade 1.0
		polyop.setFaceMatID c #all 3
		local ca = cos gp[4]
		local sa = sin gp[4]
		for v = 1 to (polyop.getNumVerts c) do
		(
			local p = polyop.getVert c v
			polyop.setVert c v [p.x * ca - p.y * sa + gp[1], p.x * sa + p.y * ca + gp[2], p.z + gp[3]]
		)
		polyop.attach ammoCrate c
	)
	local mm = Multimaterial numsubs:3 name:"M_PropAmmoCrate"
	mm.materialList[1] = makeShader "M_PropAmmoCrate_Crate" "old_military_crate" texDir fxFile
	mm.materialList[2] = makeShader "M_PropAmmoCrate_Ammo" "ammo_box" texDir fxFile
	mm.materialList[3] = makeShader "M_PropAmmoCrate_Grenade" "stick_grenade" texDir fxFile
	ammoCrate.material = mm
	append keep ammoCrate

	for o in (objects as array) where (isValidNode o) and (findItem keep o) == 0 do delete o
	for o in keep do
	(
		local bb = nodeGetBoundingBox o (matrix3 1)
		format "% size:% min:% tris:%\n" o.name (bb[2] - bb[1]) bb[1] (getTriMeshFaceCount o)[1] to:rep
	)
	close rep
	saveMaxFile outFile quiet:true
)
