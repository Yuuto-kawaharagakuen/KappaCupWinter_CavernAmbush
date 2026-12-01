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
	local outFile = projDir + "MaxData\\HideoutProps.max"
	local rep = createFile (projDir + "MaxData\\hideout_report.txt")
	local LEAN_ANGLE = 12.0

	fn makeShaderFiles matName diffPath norPath fxFile =
	(
		local m = DirectX_9_Shader name:matName
		m.effectFile = fxFile
		m.g_albedo = openBitmap diffPath
		m.g_normal = openBitmap norPath
		m.g_useNormalMap = true
		m.g_useMetallicSmoothMap = false
		m
	)

	fn makeShader matName asset texDir fxFile =
	(
		makeShaderFiles matName (texDir + asset + "_diff_1k.jpg") (texDir + asset + "_nor_dx_1k.jpg") fxFile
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
		for o in parts where isValidNode o do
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

	fn axisOrder o =
	(
		local bb = nodeGetBoundingBox o (matrix3 1)
		local e = bb[2] - bb[1]
		local ext = #(e.x, e.y, e.z)
		local order = #(1, 2, 3)
		fn byExtent a b ext: = if ext[a] > ext[b] then -1 else (if ext[a] < ext[b] then 1 else 0)
		qsort order byExtent ext:ext
		order
	)

	fn remapAxes o longTo midTo shortTo =
	(
		resetXForm o
		convertToPoly o
		local order = axisOrder o
		for v = 1 to (polyop.getNumVerts o) do
		(
			local p = polyop.getVert o v
			local src = #(p.x, p.y, p.z)
			local dst = #(0.0, 0.0, 0.0)
			dst[longTo] = src[order[1]]
			dst[midTo] = src[order[2]]
			dst[shortTo] = src[order[3]]
			polyop.setVert o v [dst[1], dst[2], dst[3]]
		)
		o
	)

	fn tiltBack o angle =
	(
		local c = cos angle
		local s = sin angle
		for v = 1 to (polyop.getNumVerts o) do
		(
			local p = polyop.getVert o v
			polyop.setVert o v [p.x, p.y * c + p.z * s, -p.y * s + p.z * c]
		)
		o
	)

	fn copyAsset o =
	(
		local c = copy o
		convertToPoly c
		c
	)

	fn removeMaterialParts parts pattern =
	(
		local kept = #()
		for o in parts do
		(
			if o.material != undefined and (classOf o.material) != Multimaterial and (matchPattern o.material.name pattern:pattern) then delete o else append kept o
		)
		kept
	)

	local keep = #()

	fn addSimple keep phDir texDir fxFile asset texName nm percent =
	(
		local parts = importAsset phDir asset
		local o = mergeParts parts nm
		if percent < 100.0 do reducePoly o percent
		polyop.setFaceMatID o #all 1
		o.material = makeShader ("M_" + nm) texName texDir fxFile
		normalizeProp o
		append keep o
		o
	)

	addSimple keep phDir texDir fxFile "stone_fire_pit" "hp_firepit" "Prop_FirePit" 50.0
	addSimple keep phDir texDir fxFile "brass_pot_01" "hp_brasspot" "Prop_BrassPot" 50.0
	addSimple keep phDir texDir fxFile "pot_enamel_01" "hp_enamelpot" "Prop_EnamelPot" 30.0
	addSimple keep phDir texDir fxFile "ceramic_pot" "hp_ceramicpot" "Prop_CeramicPot" 60.0
	addSimple keep phDir texDir fxFile "wooden_bucket_01" "hp_bucket" "Prop_Bucket" 45.0
	local stool = addSimple keep phDir texDir fxFile "wooden_stool_02" "hp_stool" "Prop_Stool" 25.0
	for v = 1 to (polyop.getNumVerts stool) do polyop.setVert stool v ((polyop.getVert stool v) * 2.3)
	addSimple keep phDir texDir fxFile "small_wooden_table_01" "hp_table" "Prop_Table" 70.0
	addSimple keep phDir texDir fxFile "wooden_bookshelf_worn" "hp_shelf" "Prop_Shelf" 40.0
	addSimple keep phDir texDir fxFile "wicker_basket_01" "hp_basket" "Prop_Basket" 18.0
	addSimple keep phDir texDir fxFile "dry_branches_medium_01" "hp_branches" "Prop_Branches" 25.0

	local rifleParts = removeMaterialParts (importAsset phDir "bolt_action_rifle_7_62") "*acces*"
	local rifle = reducePoly (mergeParts rifleParts "Prop_Rifle") 30.0
	polyop.setFaceMatID rifle #all 1
	rifle.material = makeShader "M_Prop_Rifle" "hp_rifle" texDir fxFile
	local rifleLean = copyAsset rifle
	rifleLean.name = "Prop_RifleLean"
	remapAxes rifle 1 2 3
	normalizeProp rifle
	append keep rifle
	remapAxes rifleLean 3 1 2
	tiltBack rifleLean LEAN_ANGLE
	normalizeProp rifleLean
	append keep rifleLean

	local saberParts = importAsset phDir "wooden_handle_saber"
	local saber = mergeParts saberParts "Prop_Saber"
	polyop.setFaceMatID saber #all 1
	saber.material = makeShader "M_Prop_Saber" "hp_saber" texDir fxFile
	local saberLean = copyAsset saber
	saberLean.name = "Prop_SaberLean"
	remapAxes saber 1 2 3
	normalizeProp saber
	append keep saber
	remapAxes saberLean 3 1 2
	tiltBack saberLean LEAN_ANGLE
	normalizeProp saberLean
	append keep saberLean

	fn makeSheet nm width depth segW segD heightFn uvTile =
	(
		local o = Plane name:nm length:depth width:width lengthsegs:segD widthsegs:segW mapcoords:true
		convertToPoly o
		for v = 1 to (polyop.getNumVerts o) do
		(
			local p = polyop.getVert o v
			polyop.setVert o v [p.x, p.y, heightFn p.x p.y width depth]
		)
		if uvTile != 1.0 do
		(
			for mv = 1 to (polyop.getNumMapVerts o 1) do polyop.setMapVert o 1 mv ((polyop.getMapVert o 1 mv) * uvTile)
		)
		o
	)

	fn rugHeight x y w d =
	(
		local edge = amin ((w * 0.5) - (abs x)) ((d * 0.5) - (abs y))
		local curl = if edge < 6.0 then (6.0 - edge) * 0.25 else 0.0
		0.6 + (noise3 [x / 40.0, y / 40.0, 1.7]) * 1.2 + curl
	)
	local rug = makeSheet "Prop_Rug" 240.0 150.0 24 15 rugHeight 1.0
	polyop.setFaceMatID rug #all 1
	rug.material = makeShaderFiles "M_Prop_Rug" (texDir + "Prop_Rug_diff.png") (texDir + "Prop_Rug_nor.png") fxFile
	normalizeProp rug
	append keep rug

	fn blanketHeight x y w d =
	(
		local fold = (sin (x * 3.1 + y * 1.3)) * 2.5 + (sin (x * 1.2 - y * 4.0)) * 1.5
		local lump = (noise3 [x / 35.0, y / 35.0, 4.4]) * 5.0
		amax 0.5 (2.5 + fold + lump)
	)
	local blanket = makeSheet "Prop_Blanket" 180.0 95.0 36 19 blanketHeight 1.0
	polyop.setFaceMatID blanket #all 1
	blanket.material = makeShaderFiles "M_Prop_Blanket" (texDir + "Prop_Blanket_diff.png") (texDir + "Prop_Blanket_nor.png") fxFile
	normalizeProp blanket
	append keep blanket

	local roll = Cylinder name:"Prop_Bedroll" radius:14.0 height:88.0 sides:16 heightsegs:6 mapcoords:true
	convertToPoly roll
	for v = 1 to (polyop.getNumVerts roll) do
	(
		local p = polyop.getVert roll v
		local squash = 0.85 + 0.15 * (noise3 [p.z / 20.0, 2.3, 7.1])
		polyop.setVert roll v [p.z - 44.0, p.x * squash, p.y * squash * 0.8 + 11.5]
	)
	polyop.setFaceMatID roll #all 1
	roll.material = makeShaderFiles "M_Prop_Bedroll" (texDir + "Prop_Bedroll_diff.png") (texDir + "Prop_Bedroll_nor.png") fxFile
	normalizeProp roll
	append keep roll

	local clothWidth = 200.0
	local clothTop = 185.0
	local clothBottom = 25.0
	local cloth = Plane name:"Prop_Cloth" length:(clothTop - clothBottom) width:clothWidth lengthsegs:12 widthsegs:24 mapcoords:true
	convertToPoly cloth
	for v = 1 to (polyop.getNumVerts cloth) do
	(
		local p = polyop.getVert cloth v
		local hang = (p.y + (clothTop - clothBottom) * 0.5) / (clothTop - clothBottom)
		local fold = (sin (p.x * 5.5)) * (3.0 + 4.0 * (1.0 - hang)) + (noise3 [p.x / 30.0, p.y / 30.0, 2.2]) * 3.0
		local sag = (1.0 - (abs (p.x / (clothWidth * 0.5))) ^ 2) * 6.0 * hang
		polyop.setVert cloth v [p.x, fold, clothBottom + (clothTop - clothBottom) * hang - sag]
	)
	addModifier cloth (Shell innerAmount:0.6 outerAmount:0.6)
	convertToPoly cloth
	polyop.setFaceMatID cloth #all 1
	local postL = Cylinder radius:3.5 height:200.0 sides:8 mapcoords:true pos:[-clothWidth * 0.5 - 4.0, 0, 0]
	local postR = Cylinder radius:3.5 height:200.0 sides:8 mapcoords:true pos:[clothWidth * 0.5 + 4.0, 0, 0]
	local barLength = clothWidth + 14.0
	local bar = Cylinder radius:2.5 height:barLength sides:8 mapcoords:true
	convertToPoly bar
	for v = 1 to (polyop.getNumVerts bar) do
	(
		local p = polyop.getVert bar v
		polyop.setVert bar v [p.z - barLength * 0.5, p.x, p.y + clothTop + 3.0]
	)
	for part in #(postL, postR, bar) do
	(
		convertToPoly part
		polyop.setFaceMatID part #all 2
		polyop.attach cloth part
	)
	local clothMat = Multimaterial numsubs:2 name:"M_Prop_Cloth"
	clothMat.materialList[1] = makeShaderFiles "M_Prop_Cloth_Fabric" (texDir + "Prop_Cloth_diff.png") (texDir + "Prop_Cloth_nor.png") fxFile
	clothMat.materialList[2] = makeShader "M_Prop_Cloth_Wood" "hp_stool" texDir fxFile
	cloth.material = clothMat
	normalizeProp cloth
	append keep cloth

	for o in (objects as array) where (isValidNode o) and (findItem keep o) == 0 do delete o
	for o in keep do
	(
		local bb = nodeGetBoundingBox o (matrix3 1)
		format "% size:% min:% tris:%\n" o.name (bb[2] - bb[1]) bb[1] (getTriMeshFaceCount o)[1] to:rep
	)
	close rep
	saveMaxFile outFile quiet:true
)
