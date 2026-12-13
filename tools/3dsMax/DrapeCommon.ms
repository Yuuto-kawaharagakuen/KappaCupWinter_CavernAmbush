global G_DRAPE_PROPS = #("Prop_Rug", "Prop_Blanket")
global G_SEAT_PROPS = #(
	#("Prop_FirePit", 74.0, 7.0),
	#("Prop_BrassPot", 15.0, 2.5),
	#("Prop_EnamelPot", 13.0, 2.0),
	#("Prop_CeramicPot", 33.0, 2.0),
	#("Prop_Bucket", 18.0, 2.0),
	#("Prop_Basket", 22.0, 2.0),
	#("Prop_Stool", 32.0, 2.0)
)

fn seatHeight nm wx wy floorFn gScale =
(
	local h = (floorFn (wx / gScale) (wy / gScale)) * gScale
	for s in G_SEAT_PROPS where s[1] == nm do
	(
		for ring in #(0.5, 1.0) do
		(
			for a = 0 to 337 by 22.5 do
			(
				local x = wx + s[2] * ring * (cos a)
				local y = wy + s[2] * ring * (sin a)
				h = amin h ((floorFn (x / gScale) (y / gScale)) * gScale)
			)
		)
		h -= s[3]
	)
	h
)

fn buildDrapeMesh drapes nm floorFn gScale texDir fxFile =
(
	local result = undefined
	for d in drapes do
	(
		local isRug = d[1] == "Prop_Rug"
		local w = if isRug then 240.0 else 180.0
		local dp = if isRug then 150.0 else 95.0
		local sw = if isRug then 24 else 18
		local sd = if isRug then 15 else 10
		local o = Plane length:dp width:w lengthsegs:sd widthsegs:sw mapcoords:true
		convertToPoly o
		local c = cos d[4]
		local s = sin d[4]
		for v = 1 to (polyop.getNumVerts o) do
		(
			local p = polyop.getVert o v
			local x = d[2] + p.x * c - p.y * s
			local y = d[3] + p.x * s + p.y * c
			local edge = amin ((w * 0.5) - (abs p.x)) ((dp * 0.5) - (abs p.y))
			local extra = 0.0
			if isRug then
			(
				extra = 0.6 + (noise3 [x / 40.0, y / 40.0, 1.7]) * 0.6 + (if edge < 6.0 then (6.0 - edge) * 0.25 else 0.0)
			)
			else
			(
				extra = amax 3.0 (4.0 + (sin (p.x * 3.1 + p.y * 1.3)) * 2.0 + (noise3 [x / 35.0, y / 35.0, 4.4]) * 4.0)
			)
			local z = (floorFn (x / gScale) (y / gScale)) * gScale + 3.5 + extra
			polyop.setVert o v [x, y, z]
		)
		polyop.setFaceMatID o #all (if isRug then 1 else 2)
		if result == undefined then result = o else polyop.attach result o
	)
	result.name = nm
	local mm = Multimaterial numsubs:2 name:("M_" + nm)
	local names = #("Prop_Rug", "Prop_Blanket")
	for i = 1 to 2 do
	(
		local m = DirectX_9_Shader name:("M_" + nm + "_" + names[i])
		m.effectFile = fxFile
		m.g_albedo = openBitmap (texDir + "props\\" + names[i] + "_diff.png")
		m.g_normal = openBitmap (texDir + "props\\" + names[i] + "_nor.png")
		m.g_useNormalMap = true
		m.g_useMetallicSmoothMap = false
		mm.materialList[i] = m
	)
	result.material = mm
	result
)
