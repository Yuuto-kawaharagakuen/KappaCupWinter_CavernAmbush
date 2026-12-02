(
	global g_isShieldVariant = ((maxOps.mxsCmdLineArgs)[#variant] == "shield")
	global g_mixClips = #()
	if not g_isShieldVariant then
	(
		local mixDir = (systemTools.getEnvVariable "USERPROFILE") + "\\Downloads\\"
		local mixDefs = #(#("Rifle Run.fbx", 700, false), #("Backwards Rifle Walk.fbx", 800, false), #("Strafe Left.fbx", 900, true), #("Strafe Right.fbx", 1000, true), #("Hit Reaction (1).fbx", 1100, true), #("Rifle Aiming Idle (1).fbx", 1200, true), #("Idle Crouching Aiming.fbx", 1300, true))
		for d in mixDefs do
		(
			resetMaxFile #noPrompt
			units.SystemType = #Centimeters
			frameRate = 30
			FBXImporterSetParam "Animation" true
			FBXImporterSetParam "Skin" true
			importFile (mixDir + d[1]) #noPrompt using:FBXIMP
			local mixHips = getNodeByName "mixamorig:Hips"
			local range = getTimeRange mixHips.controller #children
			local mixBones = for o in objects where matchPattern o.name pattern:"mixamorig:*" collect o
			local frames = #()
			for t = range.start to range.end do
			(
				append frames (for b in mixBones collect (at time t (if b.parent == undefined then b.transform else b.transform * (inverse b.parent.transform))))
			)
			append g_mixClips #(d[2], for b in mixBones collect b.name, frames, d[1], d[3])
		)
	)

	resetMaxFile #noPrompt
	units.SystemType = #Centimeters
	units.DisplayType = #Metric
	units.MetricType = #Centimeters
	frameRate = 30

	local scriptDir = getFilenamePath (getThisScriptFilename())
	local projDir = pathConfig.normalizePath (scriptDir + "..\\..\\")
	local fbxFile = (systemTools.getEnvVariable "USERPROFILE") + "\\Documents\\Swat\\SWAT+Operator.fbx"
	local texDir = projDir + "MaxData\\textures\\swat\\"
	local outFile = projDir + "MaxData\\Swat.max"
	local fxFile = "C:\\my\\02_Git\\01_k2Engine\\GameTemplate\\tools\\3dsMaxShader\\k2EngineShader.fx"
	global g_shieldStride = 1.0
	local shieldHandForward = 26.0
	local shieldHandDrop = 17.0
	local pistolFile =(systemTools.getEnvVariable "USERPROFILE") + "\\Downloads\\OpenGameArt\\Pistol\\FBX\\Pistol_Frame.fbx"
	if g_isShieldVariant then outFile = projDir + "MaxData\\SwatShield.max"
	global g_swatReport = createFile (projDir + (if g_isShieldVariant then "MaxData\\swat_shield_report.txt" else "MaxData\\swat_report.txt"))

	FBXImporterSetParam "Animation" true
	FBXImporterSetParam "Skin" true
	importFile fbxFile #noPrompt using:FBXIMP

	fn makeMaterial name albedo normal =
	(
		local m = DirectX_9_Shader name:name
		m.effectFile = ::g_fxFile
		m.g_albedo = openBitmap (::g_texDir + albedo)
		m.g_normal = openBitmap (::g_texDir + normal)
		m.g_useNormalMap = true
		m
	)
	global g_fxFile = fxFile
	global g_texDir = texDir

	local body = getNodeByName "sol_8_low"
	local mm = Multimaterial numsubs:4 name:"M_Swat"
	if g_isShieldVariant then
	(
		mm.materialList[1] = makeMaterial "M_SwatSBody" "SwatS_Body_Color.png" "Swat_Body_Normal.PNG"
		mm.materialList[2] = makeMaterial "M_SwatSHeadGear" "SwatS_HeadGear_Color.png" "Swat_HeadGear_Normal.PNG"
		mm.materialList[3] = makeMaterial "M_SwatSEyelashes" "SwatS_HeadGear_Color.png" "Swat_HeadGear_Normal.PNG"
		mm.materialList[4] = makeMaterial "M_SwatSPistol" "SwatS_Pistol_Color.png" "SwatS_Pistol_Normal.png"
	)
	else
	(
		mm.materialList[1] = makeMaterial "M_SwatBody" "Swat_Body_Color.PNG" "Swat_Body_Normal.PNG"
		mm.materialList[2] = makeMaterial "M_SwatHeadGear" "Swat_HeadGear_Color.PNG" "Swat_HeadGear_Normal.PNG"
		mm.materialList[3] = makeMaterial "M_SwatEyelashes" "Swat_HeadGear_Color.PNG" "Swat_HeadGear_Normal.PNG"
		mm.materialList[4] = makeMaterial "M_SwatGun" "Swat_KSVR_Color.PNG" "Swat_KSVR_Normal.PNG"
	)
	body.material = mm

	local gunRoot = getNodeByName "topGun_low"
	local gunParts = #(gunRoot)
	for c in gunRoot.children do append gunParts c
	local gun = copy gunRoot
	gun.parent = undefined
	convertToPoly gun
	for i = 2 to gunParts.count do
	(
		local c = copy gunParts[i]
		c.parent = undefined
		convertToPoly c
		polyop.attach gun c
	)
	polyop.setFaceMatID gun #all 4
	fn nodeCenter n = ( local bb = nodeGetBoundingBox n (matrix3 1); (bb[1] + bb[2]) * 0.5 )
	local gunBarrel = nodeCenter (getNodeByName "barrel_low")
	local gunStock = nodeCenter (getNodeByName "stockBack_low")
	local gunBackSight = nodeCenter (getNodeByName "backSight_low")
	for p in gunParts do delete p

	local sk = body.modifiers[#Skin]
	local hand = getNodeByName "mixamorig:RightHand"
	local bindTM = skinUtils.GetBoneBindTM body hand
	local muzzleRest = [0, 0, 0]
	if g_isShieldVariant then
	(
		delete gun
		FBXImporterSetParam "Mode" #create
		FBXImporterSetParam "Animation" false
		FBXImporterSetParam "Skin" false
		importFile pistolFile #noPrompt using:FBXIMP
		local pRoot = getNodeByName "Pistol_Frame"
		local pParts = #(pRoot)
		for c in pRoot.children do append pParts c
		gun = copy pRoot
		gun.parent = undefined
		convertToPoly gun
		for i = 2 to pParts.count do
		(
			local c = copy pParts[i]
			c.parent = undefined
			convertToPoly c
			polyop.attach gun c
		)
		for p in pParts do delete p
		polyop.setFaceMatID gun #all 4
		local fwd = normalize (gunBarrel - gunStock)
		local upR = gunBackSight - gunStock
		upR = normalize (upR - fwd * (dot upR fwd))
		local side = normalize (cross upR fwd)
		local handPos = hand.transform.translationPart
		local midPos = (getNodeByName "mixamorig:RightHandMiddle1").transform.translationPart
		local fist = handPos + (midPos - handPos) * 0.8
		local pistolTM = matrix3 fwd side upR [0, 0, 0]
		pistolTM.translation = fist - [0.5, 0, -1.0] * pistolTM
		gun.transform = gun.transform * pistolTM
		muzzleRest = [19.4, 0, 8.1] * pistolTM
		format "pistol fist:% muzzle:%\n" fist muzzleRest to:g_swatReport
	)
	local gunCheckPos = polyop.getVert gun 1
	format "hand now:%\nhand bind:%\n" hand.transform bindTM to:g_swatReport
	gun.transform = gun.transform * (inverse hand.transform) * bindTM
	local baseObj = body.baseObject
	local numBefore = polyop.getNumVerts baseObj
	select body
	max modify mode
	modPanel.setCurrentObject baseObj
	polyop.attach body gun
	body.material = mm
	local numAfter = polyop.getNumVerts body.baseObject
	format "verts before:% after:%\n" numBefore numAfter to:g_swatReport

	modPanel.setCurrentObject sk
	local handIndex = 0
	for i = 1 to (skinOps.GetNumberBones sk) do
	(
		if (skinOps.GetBoneName sk i 0) == "mixamorig:RightHand" then handIndex = i
	)
	format "hand bone index:% skin verts:%\n" handIndex (skinOps.GetNumberVertices sk) to:g_swatReport
	for v = (numBefore + 1) to numAfter do
	(
		skinOps.ReplaceVertexWeights sk v handIndex 1.0
	)
	local checkV = numBefore + 1
	format "check vert % weights:% bone:%\n" checkV (skinOps.GetVertexWeightCount sk checkV) (skinOps.GetBoneName sk (skinOps.GetVertexWeightBoneID sk checkV 1) 0) to:g_swatReport
	local deformed = snapshotAsMesh body
	format "gun vert world before:% deformed:%\n" gunCheckPos (getVert deformed checkV) to:g_swatReport
	delete deformed

	sliderTime = 0
	local low = snapshot body
	low.name = "SwatLow"
	convertToPoly low
	local opt = ProOptimizer()
	addModifier low opt
	opt.KeepUV = true
	opt.LockMat = true
	select low
	max modify mode
	modPanel.setCurrentObject opt
	opt.Calculate = true
	classOf low
	opt.VertexPercent = 18.0
	classOf low
	format "opt status:% verts:%
" opt.Calculate (getNumVerts low) to:g_swatReport
	convertToPoly low
	format "low faces:% (orig:%)\n" (polyop.getNumFaces low) (polyop.getNumFaces body.baseObject) to:g_swatReport

	local wrap = Skin_Wrap()
	addModifier low wrap
	wrap.meshList = #(body)
	wrap.engine = 0
	wrap.falloff = 1.0
	wrap.distance = 1.0
	wrap.faceLimit = 3
	wrap.weightAllVerts = true
	select low
	max modify mode
	modPanel.setCurrentObject wrap
	wrap.reset()
	wrap.ConvertToSkin false
	local newSkin = low.modifiers[#Skin]
	format "converted skin:% bones:%\n" (newSkin != undefined) (if newSkin != undefined then skinOps.GetNumberBones newSkin else 0) to:g_swatReport
	deleteModifier low wrap
	low.material = mm
	delete body
	body = low

	fn collectBones n arr =
	(
		append arr n
		for c in n.children do ::g_collectBones c arr
	)
	global g_collectBones = collectBones
	local bonesList = #()
	collectBones (getNodeByName "SWAT") bonesList
	local rest = for b in bonesList collect (at time 0 b.transform)
	local parentIndex = for b in bonesList collect (if b.parent == undefined then 0 else findItem bonesList b.parent)
	local localTM = for i = 1 to bonesList.count collect (if parentIndex[i] == 0 then rest[i] else rest[i] * (inverse rest[parentIndex[i]]))

	fn rotBetween a b =
	(
		local na = normalize a
		local nb = normalize b
		local c = dot na nb
		if c > 0.99999 then return (matrix3 1)
		local ax = normalize (cross na nb)
		local ang = acos (amin 1.0 (amax -1.0 c))
		local m = (angleAxis ang ax) as matrix3
		if (dot (normalize (na * m)) nb) < 0.999 then m = (angleAxis (-ang) ax) as matrix3
		m
	)
	global g_rotBetween = rotBetween

	fn elbowPos a b c target pole =
	(
		local l1 = distance a b
		local l2 = distance b c
		local toT = target - a
		local d = amin (length toT) (l1 + l2 - 0.01)
		local dirT = normalize toT
		local cosA = (l1 * l1 + d * d - l2 * l2) / (2.0 * l1 * d)
		cosA = amin 1.0 (amax -1.0 cosA)
		local sinA = sqrt (1.0 - cosA * cosA)
		local perp = pole - dirT * (dot pole dirT)
		perp = normalize perp
		a + dirT * (cosA * l1) + perp * (sinA * l1)
	)
	global g_elbowPos = elbowPos

	local gunDir = gunBarrel - gunStock
	local yawDeg = -90.0 - (atan2 gunDir.y gunDir.x)
	local yawM = rotateZMatrix yawDeg
	if (normalize ([gunDir.x, gunDir.y, 0] * yawM)).y > -0.99 then yawM = rotateZMatrix (-yawDeg)
	local d1 = gunDir * yawM
	local pitchDeg = atan2 d1.z (-d1.y)
	local pitchM = rotateXMatrix pitchDeg
	if abs ((normalize (d1 * pitchM)).z) > 0.01 then pitchM = rotateXMatrix (-pitchDeg)
	local aimSightTarget = [-6.0, -26.0, 163.0]
	local gunX = (transMatrix (-gunBackSight)) * yawM * pitchM * (transMatrix aimSightTarget)
	format "gun dir after:% \n" (normalize (gunDir * yawM * pitchM)) to:g_swatReport
	local muzzleAim = (gunBarrel + (normalize gunDir) * 4.0) * gunX
	format "aim muzzle (max coords):%\n" muzzleAim to:g_swatReport

	fn findBone name = ( local i = 0; for j = 1 to ::g_bonesList.count do if ::g_bonesList[j].name == name then i = j; i )
	global g_bonesList = bonesList
	local spineIdx = findBone "mixamorig:Spine1"
	local armChains = #()
	local muzzleLocal = [0, 0, 0]
	global g_kickAngle = 0.0
	if g_isShieldVariant then
	(
		local rIdx = for n in #("mixamorig:RightArm", "mixamorig:RightForeArm", "mixamorig:RightHand") collect findBone n
		local lIdx = for n in #("mixamorig:LeftArm", "mixamorig:LeftForeArm", "mixamorig:LeftHand") collect findBone n
		local rShoulder = rest[rIdx[1]].translationPart
		local lShoulder = rest[lIdx[1]].translationPart
		local reach = (distance rShoulder rest[rIdx[2]].translationPart) + (distance rest[rIdx[2]].translationPart rest[rIdx[3]].translationPart)
		local rHandPos = rest[rIdx[3]].translationPart
		local lHandPos = rest[lIdx[3]].translationPart
		local rAimT = rShoulder + (normalize [-0.34, -1.0, -0.08]) * (reach * 0.95)
		local rAimW = rest[rIdx[3]] * (transMatrix (-rHandPos)) * yawM * pitchM * (transMatrix rAimT)
		local lowTilt = rotateXMatrix 35.0
		if (normalize ([0, -1, 0] * lowTilt)).z > 0.0 then lowTilt = rotateXMatrix -35.0
		g_kickAngle = 14.0
		if (normalize ([0, -1, 0] * (rotateXMatrix g_kickAngle))).z < 0.0 then g_kickAngle = -14.0
		local rLowT = rShoulder + [-13.0, -20.0, -42.0]
		local rLowW = rest[rIdx[3]] * (transMatrix (-rHandPos)) * yawM * pitchM * lowTilt * (transMatrix rLowT)
		local lHoldT = [12.0, lShoulder.y - shieldHandForward, lShoulder.z - shieldHandDrop]
		local lHoldW = rest[lIdx[3]] * (transMatrix (-lHandPos)) * yawM * pitchM * (transMatrix lHoldT)
		local spineInv = inverse rest[spineIdx]
		append armChains #(rIdx, rAimW * spineInv, [-1.0, 0.0, -1.0], rLowW * spineInv, true)
		append armChains #(lIdx, lHoldW * spineInv, [1.0, 0.3, -1.0], lHoldW * spineInv, false)
		muzzleLocal = muzzleRest * (inverse rest[rIdx[3]])
		format "shoulders R:% L:% reach:%\naim hand:% low hand:% shield hand:%\nmuzzle aim:%\n" rShoulder lShoulder reach rAimT rLowT lHoldT (muzzleLocal * rAimW) to:g_swatReport
	)
	else
	(
		for side in #(#(#("mixamorig:RightArm", "mixamorig:RightForeArm", "mixamorig:RightHand"), [-1.0, 0.0, -1.0]), #(#("mixamorig:LeftArm", "mixamorig:LeftForeArm", "mixamorig:LeftHand"), [1.0, 0.3, -1.0])) do
		(
			local idx = for n in side[1] collect findBone n
			local handLocal = rest[idx[3]] * gunX * (inverse rest[spineIdx])
			append armChains #(idx, handLocal, side[2])
		)
	)
	global g_armChains = armChains

	fn keyInterp keys t =
	(
		if t <= keys[1][1] then return keys[1][2]
		for i = 1 to keys.count - 1 do
		(
			local k0 = keys[i]
			local k1 = keys[i + 1]
			if t <= k1[1] then
			(
				local u = (t - k0[1]) / (k1[1] - k0[1] as float)
				u = u * u * (3.0 - 2.0 * u)
				return k0[2] + (k1[2] - k0[2]) * u
			)
		)
		keys[keys.count][2]
	)
	global g_keyInterp = keyInterp

	global g_deathKeys = #(
		#("mixamorig:Hips", #pz, #(#(0, 0), #(4, 1), #(12, -6), #(24, -50), #(40, -72), #(44, -68), #(48, -72))),
		#("mixamorig:Hips", #py, #(#(0, 0), #(4, 6), #(12, 22), #(24, 28), #(40, 45))),
		#("mixamorig:Hips", #rx, #(#(0, 0), #(24, -8), #(40, -72), #(44, -70), #(48, -75))),
		#("mixamorig:Hips", #rz, #(#(0, 0), #(24, 6), #(40, 14))),
		#("mixamorig:Spine", #rx, #(#(0, 0), #(3, -8), #(14, -4), #(24, 6), #(40, -6))),
		#("mixamorig:Spine1", #rx, #(#(0, 0), #(3, -22), #(12, -12), #(24, 8), #(40, -8), #(48, -6))),
		#("mixamorig:Neck", #rx, #(#(0, 0), #(3, -18), #(12, -8), #(24, 12), #(40, -10), #(44, 4), #(48, 0))),
		#("mixamorig:Head", #rx, #(#(0, 0), #(3, -10), #(24, 6), #(40, -6))),
		#("mixamorig:LeftUpLeg", #rx, #(#(0, 0), #(4, 0), #(12, 18), #(24, -55), #(40, -20))),
		#("mixamorig:LeftLeg", #rx, #(#(0, 0), #(12, 25), #(24, 105), #(40, 70))),
		#("mixamorig:RightUpLeg", #rx, #(#(0, 0), #(12, -5), #(24, -50), #(40, -15))),
		#("mixamorig:RightLeg", #rx, #(#(0, 0), #(12, 10), #(24, 100), #(40, 60))),
		#("mixamorig:LeftFoot", #rx, #(#(0, 0), #(24, -20), #(40, 10))),
		#("mixamorig:RightFoot", #rx, #(#(0, 0), #(24, -20), #(40, 10))),
		#("mixamorig:LeftShoulder", #rx, #(#(0, 0), #(4, -10), #(24, 10), #(40, 25))),
		#("mixamorig:LeftShoulder", #rz, #(#(0, 0), #(40, -15))),
		#("mixamorig:RightShoulder", #rx, #(#(0, 0), #(4, -8), #(40, 15)))
	)

	fn boneOffset name clip t =
	(
		local rx = 0.0
		local rz = 0.0
		local pz = 0.0
		local py = 0.0
		if clip == #idle then
		(
			local ph = 360.0 * t / 60.0
			case name of
			(
				"mixamorig:Spine1": rx = 1.2 * sin ph
				"mixamorig:Neck": rx = -0.6 * sin ph
				"mixamorig:Hips": pz = 0.4 * sin ph
			)
		)
		else if clip == #walk or clip == #aimwalk then
		(
			local ph = 360.0 * t / 32.0
			local stride = if ::g_isShieldVariant then ::g_shieldStride else 1.0
			case name of
			(
				"mixamorig:Hips": (pz = 1.5 * stride * (cos (2.0 * ph)) - 1.5 * stride; rz = 4.0 * stride * sin ph)
				"mixamorig:Spine": rx = 3.0
				"mixamorig:Spine1": rz = -4.0 * stride * sin ph
				"mixamorig:LeftUpLeg": rx = -22.0 * stride * sin ph
				"mixamorig:RightUpLeg": rx = 22.0 * stride * sin ph
				"mixamorig:LeftLeg": rx = 6.0 + 32.0 * stride * (amax 0.0 (cos ph))
				"mixamorig:RightLeg": rx = 6.0 + 32.0 * stride * (amax 0.0 (-(cos ph)))
				"mixamorig:LeftFoot": rx = -8.0 * stride * (amax 0.0 (cos ph))
				"mixamorig:RightFoot": rx = -8.0 * stride * (amax 0.0 (-(cos ph)))
			)
		)
		else if clip == #shoot then
		(
			local kick = if t < 2 then t / 2.0 else exp (-(t - 2) / 2.5)
			case name of
			(
				"mixamorig:Spine1": rx = -5.0 * kick
				"mixamorig:Neck": rx = 2.0 * kick
			)
		)
		else if clip == #aim then
		(
			local ph = 360.0 * t / 30.0
			case name of
			(
				"mixamorig:Spine1": rx = 0.6 * sin ph
				"mixamorig:LeftUpLeg": rx = -8.0
				"mixamorig:LeftLeg": rx = 10.0
				"mixamorig:RightLeg": rx = 6.0
				"mixamorig:Hips": pz = -2.0
			)
		)
		else if clip == #death then
		(
			local keys = ::g_deathKeys
			for k in keys where k[1] == name do
			(
				local v = keyInterp k[3] t
				case k[2] of
				(
					#rx: rx = v
					#rz: rz = v
					#pz: pz = v
					#py: py = v
				)
			)
		)
		else if clip == #look then
		(
			local ph = 360.0 * t / 90.0
			case name of
			(
				"mixamorig:Spine": rz = 5.0 * sin ph
				"mixamorig:Spine1": (rz = 12.0 * sin (ph - 30.0); rx = 1.0 * sin (ph * 2.0))
				"mixamorig:Neck": rz = 30.0 * sin ph
				"mixamorig:Head": rz = 18.0 * sin (ph + 20.0)
			)
		)
		#(rx, rz, pz, py)
	)
	global g_boneOffset = boneOffset

	local clips = #(#(#idle, 0, 59), #(#walk, 100, 131), #(#shoot, 200, 209), #(#death, 300, 347), #(#look, 400, 489), #(#aim, 500, 529), #(#aimwalk, 600, 631))
	animationRange = interval 0 (if g_mixClips.count > 0 then 1400 else 640)
	with animate on
	(
		for c in clips do
		(
			for f = c[2] to c[3] do
			(
				local world = #()
				local isAim = (c[1] == #aim or c[1] == #shoot or c[1] == #aimwalk)
				local overrides = #()
				for i = 1 to bonesList.count do
				(
					local m = if parentIndex[i] == 0 then copy rest[i] else localTM[i] * world[parentIndex[i]]
					local ov = 0
					for k = 1 to overrides.count do if overrides[k][1] == i then ov = k
					if ov > 0 then
					(
						m = overrides[ov][2]
						if overrides[ov].count > 2 then
						(
							local cPos = (localTM[overrides[ov][3]] * m).translationPart
							local ePos = m.translationPart
							m = m * (transMatrix (-ePos)) * (rotBetween (cPos - ePos) (overrides[ov][4] - ePos)) * (transMatrix ePos)
							append overrides #(overrides[ov][3], overrides[ov][5])
						)
						world[i] = m
						at time f bonesList[i].transform = m
						continue
					)
					local ofs = boneOffset bonesList[i].name c[1] (f - c[2])
					if ofs[1] != 0.0 or ofs[2] != 0.0 then
					(
						local p = m.translationPart
						m = m * (transMatrix (-p)) * (rotateXMatrix ofs[1]) * (rotateZMatrix ofs[2]) * (transMatrix p)
					)
					if ofs[3] != 0.0 or ofs[4] != 0.0 then m.translation = m.translation + [0, ofs[4], ofs[3]]
					if isAim or (g_isShieldVariant and c[1] != #death) then
					(
						for ch in armChains where ch[1][1] == i do
						(
							local idx = ch[1]
							local handW = (if g_isShieldVariant and not isAim then ch[4] else ch[2]) * world[spineIdx]
							if g_isShieldVariant and ch[5] and c[1] == #shoot then
							(
								local t = f - c[2]
								local kick = if t < 1 then t else exp (-(t - 1) / 2.0)
								local hp = handW.translationPart
								local km = rotateXMatrix (g_kickAngle * kick)
								handW = handW * (transMatrix (-hp)) * km * (transMatrix hp)
							)
							local target = handW.translationPart
							local aPos = m.translationPart
							local foreW0 = localTM[idx[2]] * m
							local bPos = foreW0.translationPart
							local cPos0 = (localTM[idx[3]] * foreW0).translationPart
							local ePos = elbowPos aPos bPos cPos0 target ch[3]
							m = m * (transMatrix (-aPos)) * (rotBetween (bPos - aPos) (ePos - aPos)) * (transMatrix aPos)
							append overrides #(idx[2], localTM[idx[2]] * m, idx[3], target, handW)
						)
					)
					world[i] = m
					at time f bonesList[i].transform = m
				)
			)
		)
	)
	if g_mixClips.count > 0 then
	(
		local rHandIdx = findBone "mixamorig:RightHand"
		local lArmIdx = findBone "mixamorig:LeftArm"
		local lForeIdx = findBone "mixamorig:LeftForeArm"
		local lHandIdx = findBone "mixamorig:LeftHand"
		local relLR = rest[lHandIdx] * (inverse rest[rHandIdx])
		local gunDirLocal = normalize ((normalize gunDir) * (inverse rest[rHandIdx].rotationPart as matrix3))
		with animate on
		(
			for clip in g_mixClips do
			(
				local map = for b in bonesList collect (findItem clip[2] b.name)
				local handFix = matrix3 1
				format "mixamo % at % frames:% mapped:%\n" clip[4] clip[1] clip[3].count ((for j in map where j > 0 collect j).count) to:g_swatReport
				for k = 1 to clip[3].count do
				(
					local f = clip[1] + k - 1
					local mats = clip[3][k]
					local world1 = #()
					for i = 1 to bonesList.count do
					(
						local j = map[i]
						if j > 0 then
						(
							local m = copy mats[j]
							if parentIndex[i] == 0 or bonesList[i].name == "mixamorig:Hips" then
							(
								m = matrix3 (m.row1 * 100.0) (m.row2 * 100.0) (m.row3 * 100.0) m.row4
								world1[i] = m
							)
							else
							(
								m.row4 = m.row4 / 100.0
								world1[i] = m * world1[parentIndex[i]]
							)
						)
						else world1[i] = if parentIndex[i] == 0 then copy rest[i] else localTM[i] * world1[parentIndex[i]]
					)
					if k == 1 and clip[5] then
					(
						local handRot = world1[rHandIdx].rotationPart as matrix3
						local dirW = normalize (gunDirLocal * handRot)
						local levelW = normalize [dirW.x, dirW.y, 0.0]
						local levelLocal = normalize (levelW * (inverse handRot))
						handFix = rotBetween gunDirLocal levelLocal
						format "  gun pitch fix:% deg\n" (asin dirW.z) to:g_swatReport
					)
					local rightHandW = handFix * world1[rHandIdx]
					local handTarget = relLR * rightHandW
					local aPos = world1[lArmIdx].translationPart
					local bPos = world1[lForeIdx].translationPart
					local cPos = world1[lHandIdx].translationPart
					local tPos = handTarget.translationPart
					local ePos = elbowPos aPos bPos cPos tPos [1.0, 0.3, -1.0]
					local upperW = world1[lArmIdx] * (transMatrix (-aPos)) * (rotBetween (bPos - aPos) (ePos - aPos)) * (transMatrix aPos)
					local foreW = (world1[lForeIdx] * (inverse world1[lArmIdx])) * upperW
					local handNow = ((world1[lHandIdx] * (inverse world1[lForeIdx])) * foreW).translationPart
					local fp = foreW.translationPart
					foreW = foreW * (transMatrix (-fp)) * (rotBetween (handNow - fp) (tPos - fp)) * (transMatrix fp)
					local world2 = #()
					for i = 1 to bonesList.count do
					(
						local m = if i == rHandIdx then rightHandW else if i == lArmIdx then upperW else if i == lForeIdx then foreW else if i == lHandIdx then handTarget else if parentIndex[i] == 0 then world1[i] else (world1[i] * (inverse world1[parentIndex[i]])) * world2[parentIndex[i]]
						world2[i] = m
						at time f bonesList[i].transform = m
					)
				)
			)
		)
	)
	format "bones:% clips written\n" bonesList.count to:g_swatReport

	body.name = "SwatSoldier"
	if not g_isShieldVariant then
	(
		sliderTime = 0
		local rHandNode = getNodeByName "mixamorig:RightHand"
		local rifleMuzzleLocal = (gunBarrel + (normalize gunDir) * 4.0) * (inverse rest[findBone "mixamorig:RightHand"])
		local muzzlePoint = Point name:"SoldierMuzzle" size:5
		muzzlePoint.transform = (transMatrix rifleMuzzleLocal) * (at time 0 rHandNode.transform)
		muzzlePoint.parent = rHandNode
		for t in #(500, 1200, 1300) do format "rifle muzzle t:% pos:%\n" t (at time t muzzlePoint.transform.translationPart) to:g_swatReport
	)
	if g_isShieldVariant then
	(
		body.name = "SwatShield"
		sliderTime = 0
		fn makeHelper helperName parentName localPos =
		(
			local par = getNodeByName parentName
			local p = Point name:helperName size:5
			p.transform = (transMatrix localPos) * (at time 0 par.transform)
			p.parent = par
			p
		)
		makeHelper "SoldierMuzzle" "mixamorig:RightHand" muzzleLocal
		local holdHandTM = at time 500 (getNodeByName "mixamorig:LeftHand").transform
		local holdPalm = (holdHandTM.translationPart + (at time 500 (getNodeByName "mixamorig:LeftHandMiddle1").transform.translationPart)) * 0.5
		format "palm offset from wrist:%\n" (holdPalm - holdHandTM.translationPart) to:g_swatReport
		makeHelper "ShieldMount" "mixamorig:LeftHand" ((holdPalm - [0.0, 8.4, 53.0]) * (inverse holdHandTM))
		local probes = #(
			#("mixamorig:LeftLeg", 7.0), #("mixamorig:RightLeg", 7.0),
			#("mixamorig:LeftFoot", 6.0), #("mixamorig:RightFoot", 6.0),
			#("mixamorig:LeftToeBase", 5.0), #("mixamorig:RightToeBase", 5.0),
			#("mixamorig:LeftUpLeg|mixamorig:LeftLeg", 9.0), #("mixamorig:RightUpLeg|mixamorig:RightLeg", 9.0),
			#("mixamorig:LeftLeg|mixamorig:LeftFoot", 7.0), #("mixamorig:RightLeg|mixamorig:RightFoot", 7.0),
			#("mixamorig:Spine2", 16.0), #("mixamorig:Spine1", 15.0), #("mixamorig:Head", 13.0),
			#("mixamorig:LeftForeArm", 5.0), #("mixamorig:LeftArm|mixamorig:LeftForeArm", 6.0),
			#("mixamorig:RightForeArm", 5.0), #("mixamorig:RightHand", 5.0), #("mixamorig:RightArm|mixamorig:RightForeArm", 6.0),
			#("mixamorig:RightForeArm|mixamorig:RightHand", 5.0), #("SoldierMuzzle", 2.0)
		)
		fn probePos spec t =
		(
			local parts = filterString spec "|"
			local a = at time t (getNodeByName parts[1]).transform.translationPart
			if parts.count == 1 then a else (a + (at time t (getNodeByName parts[2]).transform.translationPart)) * 0.5
		)
		fn shieldBackY localX =
		(
			local d = (abs localX) - 18.0
			2.4 + (if d > 0.0 then d * (tan 30.0) else 0.0)
		)
		local worst = 1.0e9
		local worstText = ""
		local gripWorst = 0.0
		for pr in probes do for part in (filterString pr[1] "|") where (getNodeByName part) == undefined do format "MISSING %\n" part to:g_swatReport
		probes = for pr in probes where (for part in (filterString pr[1] "|") where (getNodeByName part) == undefined collect part).count == 0 collect pr
		try (
		for c in #(#(0, 59), #(100, 131), #(200, 209), #(400, 489), #(500, 529), #(600, 631)) do
		(
			for t = c[1] to c[2] do
			(
				local mount = at time t (getNodeByName "ShieldMount").transform.translationPart
				for pr in probes do
				(
					local p = (probePos pr[1] t) - mount
					if (abs p.x) < 29.3 + pr[2] and p.z > -pr[2] and p.z < 112.0 + pr[2] then
					(
						local clear = p.y - (shieldBackY (amax -29.3 (amin 29.3 p.x))) - pr[2]
						if clear < worst then (worst = clear; worstText = pr[1] + " t:" + (t as string))
						if clear < 0.0 then format "HIT % t:% clear:%\n" pr[1] t clear to:g_swatReport
					)
				)
				local lh = at time t (getNodeByName "mixamorig:LeftHand").transform.translationPart
				local lm = at time t (getNodeByName "mixamorig:LeftHandMiddle1").transform.translationPart
				local palm = (lh + lm) * 0.5 - mount
				local grip = distance palm [0.0, 8.4, 53.0]
				if grip > gripWorst then gripWorst = grip
			)
		)
		format "shield clearance worst:% at % / palm-grip max distance:%\n" worst worstText gripWorst to:g_swatReport
		) catch (format "CHECK ERROR: %\n" (getCurrentException()) to:g_swatReport)
		for t in #(0, 500, 205) do
		(
			format "t:% muzzle:% mount:% lhand:%\n" t (at time t (getNodeByName "SoldierMuzzle").transform.translationPart) (at time t (getNodeByName "ShieldMount").transform.translationPart) (at time t (getNodeByName "mixamorig:LeftHand").transform.translationPart) to:g_swatReport
		)
	)
	close g_swatReport
	sliderTime = 0
	saveMaxFile outFile quiet:true
)
