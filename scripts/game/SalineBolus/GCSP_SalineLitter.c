modded class SCR_ConsumableItemComponent
{
	//------------------------------------------------------------------------------------------------
	override void ACE_Medical_SpawnLitter(vector patientPos)
	{
		IEntity bag = GetOwner();
		InventoryItemComponent item = InventoryItemComponent.Cast(bag.FindComponent(InventoryItemComponent));
		if (!SCR_ConsumableSalineBag.Cast(GetConsumableEffect()) || !item || !SCR_SalineBagStorageSlot.Cast(item.GetParentSlot()))
		{
			super.ACE_Medical_SpawnLitter(patientPos);
			return;
		}

		if (!Replication.IsServer())
			return;

		SCR_ConsumableItemComponentClass data = SCR_ConsumableItemComponentClass.Cast(GetComponentData(bag));
		if (!data)
			return;

		// ACE supplies the matching used model and its garbage collection timer.
		foreach (ACE_PrefabVariantsConfig config : data.ACE_Medical_GetLitterPrefabConfigs())
		{
			Resource used = Resource.Load(config.GetRandomVariant());
			if (!used || !used.IsValid())
				continue;

			EntitySpawnParams spawn = new EntitySpawnParams();
			spawn.TransformMode = ETransformMode.WORLD;
			spawn.Transform[3] = bag.GetOrigin();
			GetGame().SpawnEntityPrefab(used, bag.GetWorld(), spawn);
			return;
		}
	}
}

modded class ACE_Medical_LitterComponent
{
	protected vector m_vGCSP_Landing[4];
	protected float m_fGCSP_Height;
	protected float m_fGCSP_Start;

	//------------------------------------------------------------------------------------------------
	override protected void OnPostInit(IEntity owner)
	{
		super.OnPostInit(owner);
		if (!GetGame().InPlayMode() || !owner.GetPrefabData())
			return;

		ResourceName prefab = owner.GetPrefabData().GetPrefabName();
		if (!prefab.EndsWith("/ACE_Medical_LitterSalineBag_US.et") && !prefab.EndsWith("/ACE_Medical_LitterSalineBag_USSR.et"))
			return;

		GetGame().GetCallqueue().Call(GCSP_Drop);
	}

	//------------------------------------------------------------------------------------------------
	protected void GCSP_Drop()
	{
		IEntity bag = GetOwner();
		bag.GetWorldTransform(m_vGCSP_Landing);
		m_fGCSP_Height = bag.GetOrigin()[1];
		TraceParam trace = new TraceParam();
		trace.Flags = TraceFlags.WORLD | TraceFlags.ENTS;
		trace.TargetLayers = EPhysicsLayerPresets.Building;
		trace.Exclude = bag;
		if (!SCR_TerrainHelper.SnapAndOrientToTerrain(m_vGCSP_Landing, trace: trace))
			return;

		m_vGCSP_Landing[3] = m_vGCSP_Landing[3] + vector.Up * 0.004;
		m_fGCSP_Start = bag.GetWorld().GetWorldTime();
		GCSP_Fall();
	}

	//------------------------------------------------------------------------------------------------
	protected void GCSP_Fall()
	{
		IEntity bag = GetOwner();
		float seconds = (bag.GetWorld().GetWorldTime() - m_fGCSP_Start) * 0.001;
		float height = m_fGCSP_Height - 4.905 * seconds * seconds;
		if (height > m_vGCSP_Landing[3][1])
		{
			vector position = m_vGCSP_Landing[3];
			position[1] = height;
			bag.SetOrigin(position);
			bag.Update();
			GetGame().GetCallqueue().CallLater(GCSP_Fall, 16);
			return;
		}

		bag.SetTransform(m_vGCSP_Landing);
		bag.Update();
	}
}
