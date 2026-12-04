(
	resetMaxFile #noPrompt
	units.SystemType = #Centimeters
	units.DisplayType = #Metric
	units.MetricType = #Centimeters

	local scriptDir = getFilenamePath (getThisScriptFilename())
	local projDir = pathConfig.normalizePath (scriptDir + "..\\..\\")
	local srcDir = (systemTools.getEnvVariable "USERPROFILE") + "\\Downloads\\Sketchfab\\character-type-tactical-man-1\\"
	local objFile = srcDir + "source\\obj\\Character (Type Tactical Man 1).obj"
	local texDir = srcDir + "textures\\"
	local outDir = projDir + "MaxData\\Mixamo\\"
	makeDir outDir all:true
	local outFile = outDir + "Captain_ForMixamo.fbx"
	local report = createFile (outDir + "captain_mixamo_report.txt")

	importFile objFile #noPrompt

	local texNames = #(#("Body", "Body_diffu"), #("Hats", "Hat_diffus"), #("Bottoms", "Bottom_dif"), #("Shoes", "Shoes_diff"), #("Tops", "Top_diffus"), #("Eyewear", "Eyewear_di"), #("Gloves", "Glove_diff"), #("Eyes", "Body_diffu"), #("Eyelashes", "Body_diffu"))
	local total = 0
	for o in geometry do
	(
		convertToMesh o
		local nv = getNumVerts o
		total += nv
		format "% verts:% min:% max:%\n" o.name nv o.min o.max to:report
		for t in texNames where t[1] == o.name do
		(
			local m = StandardMaterial name:o.name
			m.diffuseMap = Bitmaptexture filename:(texDir + "Character_(Type_Tactical_Man_1)_" + t[2] + ".png")
			o.material = m
		)
	)
	format "total verts:%\n" total to:report

	local parts = for o in geometry collect o
	local merged = parts[1]
	for i = 2 to parts.count do meshop.attach merged parts[i] attachMat:#IDToMat condenseMat:true
	merged.name = "Captain"
	resetXForm merged
	convertToMesh merged
	meshop.weldVertsByThreshold merged #all 0.001
	format "merged verts:% faces:% min:% max:%\n" (getNumVerts merged) (getNumFaces merged) merged.min merged.max to:report

	FBXExporterSetParam "Animation" false
	FBXExporterSetParam "Skin" false
	FBXExporterSetParam "Shape" false
	FBXExporterSetParam "SmoothingGroups" true
	FBXExporterSetParam "EmbedTextures" false
	FBXExporterSetParam "UpAxis" "Y"
	FBXExporterSetParam "FileVersion" "FBX201800"
	exportFile outFile #noPrompt using:FBXEXP
	format "exported:% size:%\n" outFile (getFileSize outFile) to:report

	resetMaxFile #noPrompt
	local rpgFile = (systemTools.getEnvVariable "USERPROFILE") + "\\Downloads\\Sketchfab\\rpg-7-free-model\\source\\export 2.fbx"
	FBXImporterSetParam "Animation" false
	importFile rpgFile #noPrompt using:FBXIMP
	format "--- rpg\n" to:report
	for o in objects do
	(
		local info = ""
		if superClassOf o == GeometryClass then info = "verts:" + ((getNumVerts (snapshotAsMesh o)) as string) + " mat:" + (if o.material != undefined then o.material.name else "none")
		format "% class:% parent:% pos:% min:% max:% %\n" o.name (classOf o) (if o.parent != undefined then o.parent.name else "-") o.pos o.min o.max info to:report
		if superClassOf o == GeometryClass and classOf o.material == Multimaterial then
		(
			for i = 1 to o.material.numsubs do format "  sub % %\n" i (if o.material[i] != undefined then o.material[i].name else "none") to:report
		)
	)
	close report
)
