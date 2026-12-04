(
	resetMaxFile #noPrompt
	units.SystemType = #Centimeters
	units.DisplayType = #Metric
	units.MetricType = #Centimeters
	frameRate = 30

	local scriptDir = getFilenamePath (getThisScriptFilename())
	local projDir = pathConfig.normalizePath (scriptDir + "..\\..\\")
	local dl = (systemTools.getEnvVariable "USERPROFILE") + "\\Downloads\\"
	local texDir = projDir + "MaxData\\textures\\captain\\"
	local outFile = projDir + "MaxData\\Captain.max"
	local rpgFile = dl + "Sketchfab\\rpg-7-free-model\\source\\export 2.fbx"
	local fxFile = "C:\\my\\02_Git\\01_k2Engine\\GameTemplate\\tools\\3dsMaxShader\\k2EngineShader.fx"
	global g_capReport = createFile (projDir + "MaxData\\captain_report.txt")

	local baseFile = "Rifle Aiming Idle (2)"
	local clipDefs = #(
		#("Captain_Idle", "Rifle Idle", true),
		#("Captain_Walk", "Rifle Walk", true),
		#("Captain_Shoot", "Rifle Aiming Idle (2)", true),
		#("Captain_Death", "Dying", true),
		#("Captain_Look", "Rifle Idle", true),
		#("Captain_Aim", "Rifle Aiming Idle (2)", true),
		#("Captain_AimWalk", "Rifle Walk", true),
		#("Captain_Run", "Rifle Run (1)", true),
		#("Captain_Back", "Backwards Rifle Walk", false),
		#("Captain_StrafeL", "Strafe Left", false),
		#("Captain_StrafeR", "Strafe Right", false),
		#("Captain_Hit", "Hit Reaction (1)", false),
		#("Captain_AimIdle", "Rifle Aiming Idle (2)", true),
		#("Captain_CrouchAim", "Idle Crouching Aiming", false)
	)

	local rpgScale = 95.0 / 8.3196
	local rpgGrip = [0.0, 0.05, -0.45]
	local rpgFront = [0.0, 2.5956, 0.42]
	local rpgAxisZ = 0.42
	local rocketLocalAxis = [0.5228, 0.0, 1.4209]
	local rocketSeat = -0.8

	fn collectBones n arr =
	(
		append arr n
		for c in n.children do ::g_capCollectBones c arr
	)
	global g_capCollectBones = collectBones

	fn lastKeyTime bonesList =
	(
		local hi = 0
		for o in bonesList do
		(
			for c in #(o.position.controller, o.rotation.controller) do
			(
				local ks = try c.keys catch #()
				if ks.count > 0 and (ks[ks.count].time as integer) / TicksPerFrame > hi then hi = (ks[ks.count].time as integer) / TicksPerFrame
				for i = 1 to (try c.numSubs catch 0) do
				(
					local sk = try c[i].controller.keys catch #()
					if sk.count > 0 and (sk[sk.count].time as integer) / TicksPerFrame > hi then hi = (sk[sk.count].time as integer) / TicksPerFrame
				)
			)
		)
		hi
	)

	fn importFbx path =
	(
		FBXImporterSetParam "Mode" #create
		FBXImporterSetParam "Animation" true
		FBXImporterSetParam "Skin" true
		importFile path #noPrompt using:FBXIMP
	)

	local loaded = #()
	local clipData = #()
	for c in clipDefs do
	(
		local idx = 0
		for i = 1 to loaded.count where loaded[i][1] == c[2] do idx = i
		if idx == 0 then
		(
			resetMaxFile #noPrompt
			units.SystemType = #Centimeters
			frameRate = 30
			importFbx (dl + c[2] + ".fbx")
			local hips = getNodeByName "mixamorig:Hips"
			local bl = #()
			collectBones hips bl
			bl = for b in bl where matchPattern b.name pattern:"mixamorig:*" collect b
			local last = lastKeyTime bl
			local frames = #()
			for f = 0 to last do
			(
				at time f
				(
					append frames (for b in bl collect (if b == hips then b.transform else b.transform * (inverse b.parent.transform)))
				)
			)
			local drift = (at time last hips.transform.pos) - (at time 0 hips.transform.pos)
			append loaded #(c[2], last, (for b in bl collect b.name), frames)
			idx = loaded.count
			format "source % frames:0..% bones:% hipsDrift:%\n" c[2] last bl.count drift to:g_capReport
		)
		append clipData #(c[1], idx, c[3])
	)

	resetMaxFile #noPrompt
	units.SystemType = #Centimeters
	frameRate = 30
	importFbx (dl + baseFile + ".fbx")
	sliderTime = 0
	local bodyNode = getNodeByName "Captain"
	local hips = getNodeByName "mixamorig:Hips"
	local allBones = #()
	collectBones hips allBones
	allBones = for b in allBones where matchPattern b.name pattern:"mixamorig:*" collect b
	local restLocal = for b in allBones collect (if b == hips then b.transform else b.transform * (inverse b.parent.transform))

	global g_capFx = fxFile
	global g_capTexDir = texDir
	fn makeMat matName albedo normal =
	(
		local m = DirectX_9_Shader name:matName
		m.effectFile = ::g_capFx
		m.g_albedo = openBitmap (::g_capTexDir + albedo)
		if normal != "" then
		(
			m.g_normal = openBitmap (::g_capTexDir + normal)
			m.g_useNormalMap = true
		)
		else m.g_useNormalMap = false
		m.g_useMetallicSmoothMap = false
		m
	)
	local matDefs = #(
		#("M_CapBody", "Cap_Body_C.png", "Cap_Body_N.png"),
		#("M_CapEyes", "Cap_Body_C.png", ""),
		#("M_CapLashes", "Cap_Body_C.png", ""),
		#("M_CapHat", "Cap_Hat_C.png", "Cap_Hat_N.png"),
		#("M_CapPants", "Cap_Pants_C.png", "Cap_Pants_N.png"),
		#("M_CapShoes", "Cap_Shoes_C.png", "Cap_Shoes_N.png"),
		#("M_CapTop", "Cap_Top_C.png", "Cap_Top_N.png"),
		#("M_CapEyewear", "Cap_Eyewear_C.png", "Cap_Eyewear_N.png"),
		#("M_CapGlove", "Cap_Glove_C.png", "Cap_Glove_N.png"),
		#("M_RpgMetal", "Rpg_Metal_C.png", "Rpg_Metal_N.png"),
		#("M_RpgGrip", "Rpg_Grip_C.png", "Rpg_Grip_N.png"),
		#("M_RpgWood", "Rpg_Wood_C.png", "Rpg_Wood_N.png"),
		#("M_RpgTrigger", "Rpg_Trigger_C.png", "Rpg_Trigger_N.png"),
		#("M_RpgBast", "Rpg_Bast_C.png", "Rpg_Bast_N.png"),
		#("M_RpgRocket", "Rpg_Rocket_C.png", "Rpg_Rocket_N.png")
	)
	local mm = Multimaterial numsubs:matDefs.count name:"M_Captain"
	for i = 1 to matDefs.count do mm.materialList[i] = makeMat matDefs[i][1] matDefs[i][2] matDefs[i][3]

	local combined = Editable_Mesh name:"CaptainMesh"
	combined.mesh = snapshotAsMesh bodyNode
	convertToPoly combined
	local partNames = #("Body", "Eyes", "Eyelashes", "Hats", "Bottoms", "Shoes", "Tops", "Eyewear", "Gloves")
	local srcMat = bodyNode.material
	local idMap = #()
	for j = 1 to srcMat.materialList.count do
	(
		local slot = findItem partNames srcMat.materialList[j].name
		idMap[srcMat.materialIDList[j]] = slot
		format "src mat id:% name:% -> slot:%\n" srcMat.materialIDList[j] srcMat.materialList[j].name slot to:g_capReport
	)
	for f = 1 to (polyop.getNumFaces combined) do
	(
		local id = polyop.getFaceMatID combined f
		local slot = if id <= idMap.count and idMap[id] != undefined then idMap[id] else 1
		polyop.setFaceMatID combined f slot
	)
	local idCount = for i = 1 to 9 collect 0
	local idLow = for i = 1 to 9 collect 1e9
	local idHigh = for i = 1 to 9 collect -1e9
	for f = 1 to (polyop.getNumFaces combined) do
	(
		local id = polyop.getFaceMatID combined f
		idCount[id] += 1
		local c = polyop.getFaceCenter combined f
		if c.z < idLow[id] then idLow[id] = c.z
		if c.z > idHigh[id] then idHigh[id] = c.z
	)
	for i = 1 to 9 do format "id % faces:% z:%..%\n" i idCount[i] idLow[i] idHigh[i] to:g_capReport
	local bodyVerts = polyop.getNumVerts combined
	format "body verts:%\n" bodyVerts to:g_capReport

	local before = for o in objects collect o
	FBXImporterSetParam "Mode" #merge
	FBXImporterSetParam "Animation" false
	importFile rpgFile #noPrompt using:FBXIMP
	local launcher = getNodeByName "pCube12"
	local rocket = getNodeByName "pCylinder8"
	convertToPoly launcher
	convertToPoly rocket
	for f = 1 to (polyop.getNumFaces launcher) do polyop.setFaceMatID launcher f ((polyop.getFaceMatID launcher f) + 9)
	polyop.setFaceMatID rocket #all 15
	resetXForm launcher
	convertToPoly launcher
	launcher.pivot = [0, 0, 0]
	resetXForm rocket
	convertToPoly rocket
	rocket.pivot = [0, 0, 0]
	format "launcher tm:% rocket tm:%\n" launcher.transform rocket.transform to:g_capReport
	delete (for o in objects where findItem before o == 0 and o != launcher and o != rocket and isValidNode o collect o)

	local rh = getNodeByName "mixamorig:RightHand"
	local rhi = getNodeByName "mixamorig:RightHandMiddle1"
	local lh = getNodeByName "mixamorig:LeftHand"
	local lhi = getNodeByName "mixamorig:LeftHandMiddle1"
	local palm = rh.transform.pos + 0.5 * (rhi.transform.pos - rh.transform.pos)
	local leftPalm = lh.transform.pos + 0.5 * (lhi.transform.pos - lh.transform.pos)
	local fwd = normalize (leftPalm - palm)
	fwd = normalize [0, -(sqrt (fwd.x * fwd.x + fwd.y * fwd.y)), fwd.z]
	local side = normalize (cross fwd [0, 0, 1])
	local up = normalize (cross side fwd)
	local rotTM = matrix3 side fwd up [0, 0, 0]
	local rpgTM = (scaleMatrix [rpgScale, rpgScale, rpgScale]) * rotTM
	rpgTM.row4 = palm - (rpgGrip * rpgTM)
	format "palm:% leftPalm:% fwd:% dist:%\n" palm leftPalm fwd (distance palm leftPalm) to:g_capReport

	launcher.transform = rpgTM
	resetXForm launcher
	convertToPoly launcher
	rocket.transform = (transMatrix [-rocketLocalAxis.x, rpgFront.y - rocketSeat, rpgAxisZ - rocketLocalAxis.z]) * rpgTM
	resetXForm rocket
	convertToPoly rocket

	combined.material = mm
	launcher.material = mm
	rocket.material = mm
	local launcherFirst = (polyop.getNumVerts combined) + 1
	polyop.attach combined launcher
	local launcherLast = polyop.getNumVerts combined
	polyop.attach combined rocket
	local rocketLast = polyop.getNumVerts combined
	format "launcher verts:%..% rocket verts:%..%\n" launcherFirst launcherLast (launcherLast + 1) rocketLast to:g_capReport
	combined.material = mm
	local finalIds = for i = 1 to matDefs.count collect 0
	for f = 1 to (polyop.getNumFaces combined) do
	(
		local id = polyop.getFaceMatID combined f
		if id >= 1 and id <= finalIds.count then finalIds[id] += 1
	)
	format "final ids:%\n" finalIds to:g_capReport

	local wrap = Skin_Wrap()
	addModifier combined wrap
	wrap.meshList = #(bodyNode)
	wrap.engine = 0
	wrap.falloff = 1.0
	wrap.distance = 1.0
	wrap.faceLimit = 3
	wrap.weightAllVerts = true
	select combined
	max modify mode
	modPanel.setCurrentObject wrap
	wrap.reset()
	wrap.ConvertToSkin false
	local sk = combined.modifiers[#Skin]
	deleteModifier combined wrap
	format "skin:%\n" (sk != undefined) to:g_capReport

	local rocketBone = Point name:"CaptainRocket" size:5
	rocketBone.transform = matrix3 side fwd up ([0, rpgFront.y, rpgAxisZ] * rpgTM)
	rocketBone.parent = rh
	local muzzle = Point name:"CaptainMuzzle" size:5
	muzzle.transform = matrix3 side fwd up ([0, rpgFront.y, rpgAxisZ] * rpgTM)
	muzzle.parent = rh

	modPanel.setCurrentObject sk
	local boneIndex = #()
	for i = 1 to (skinOps.GetNumberBones sk) do append boneIndex (skinOps.GetBoneName sk i 0)
	fn boneSlot sk boneIndex boneNode =
	(
		local bi = 0
		for i = 1 to (skinOps.GetNumberBones sk) where (skinOps.GetBoneName sk i 0) == boneNode.name do bi = i
		if bi == 0 then
		(
			skinOps.addBone sk boneNode 1
			for i = 1 to (skinOps.GetNumberBones sk) where (skinOps.GetBoneName sk i 0) == boneNode.name do bi = i
		)
		format "bone slot % = %\n" boneNode.name bi to:::g_capReport
		bi
	)
	local rhSlot = boneSlot sk boneIndex rh
	for v = launcherFirst to launcherLast do skinOps.ReplaceVertexWeights sk v rhSlot 1.0
	local rocketSlot = boneSlot sk boneIndex rocketBone
	for v = launcherLast + 1 to rocketLast do skinOps.ReplaceVertexWeights sk v rocketSlot 1.0
	delete bodyNode

	local root = Dummy name:"CaptainRoot" pos:[0, 0, 0] boxsize:[10, 10, 10]
	hips.parent = root

	for b in allBones do deleteKeys b #allKeys
	local clipList = ""
	local offset = 0
	animate on
	(
		for c in clipData do
		(
			local src = loaded[c[2]]
			local nodes = for n in src[3] collect getNodeByName n
			local restIdx = for n in nodes collect (if n != undefined then findItem allBones n else 0)
			for f = 0 to src[2] do
			(
				local tms = src[4][f + 1]
				at time (offset + f)
				(
					for i = 1 to nodes.count where nodes[i] != undefined do
					(
						if nodes[i] == hips then nodes[i].transform = tms[i]
						else
						(
							local tm = copy tms[i]
							if not c[3] and restIdx[i] > 0 then tm.row4 = restLocal[restIdx[i]].row4
							nodes[i].transform = tm * nodes[i].parent.transform
						)
					)
				)
			)
			if clipList != "" then clipList += ","
			clipList += c[1] + ":" + (offset as string) + ":" + ((offset + src[2]) as string)
			offset = (ceil ((offset + src[2] + 10) / 100.0)) as integer * 100
		)
	)
	animationRange = interval 0 offset
	sliderTime = 0
	format "clips:%\n" clipList to:g_capReport
	format "muzzle:% rocket:%\n" muzzle.pos rocketBone.pos to:g_capReport
	saveMaxFile outFile quiet:true
	format "saved %\n" outFile to:g_capReport
	close g_capReport
)
