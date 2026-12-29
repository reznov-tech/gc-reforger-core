class GCSP_PressSalineBagAction : ScriptedUserAction
{
	[Attribute("0", UIWidgets.ComboBox, "Arm carrying this bag", enums: ParamEnumArray.FromEnum(ECharacterHitZoneGroup))]
	protected ECharacterHitZoneGroup m_eArm;

	protected SCR_SalineStorageComponent m_Storage;
	protected RplId m_BagId = RplId.Invalid();

	//------------------------------------------------------------------------------------------------
	override void Init(IEntity pOwnerEntity, GenericComponent pManagerComponent)
	{
		m_Storage = SCR_SalineStorageComponent.Cast(pOwnerEntity.FindComponent(SCR_SalineStorageComponent));
	}

	//------------------------------------------------------------------------------------------------
	protected IEntity GetBag()
	{
		if (!m_Storage)
			return null;

		for (int i, count = m_Storage.GetSlotsCount(); i < count; i++)
		{
			SCR_SalineBagStorageSlot slot = SCR_SalineBagStorageSlot.Cast(m_Storage.GetSlot(i));
			if (slot && slot.GetAssociatedHZGroup() == m_eArm)
				return slot.GetAttachedEntity();
		}

		return null;
	}

	//------------------------------------------------------------------------------------------------
	override bool CanBeShownScript(IEntity user)
	{
		ChimeraCharacter patient = ChimeraCharacter.Cast(GetOwner());
		ChimeraCharacter medic = ChimeraCharacter.Cast(user);
		if (!patient || !medic || patient == medic || !GetBag())
			return false;

		CharacterControllerComponent targetController = patient.GetCharacterController();
		CharacterControllerComponent controller = medic.GetCharacterController();
		if (!targetController || targetController.GetLifeState() == ECharacterLifeState.DEAD)
			return false;

		return controller && controller.GetLifeState() == ECharacterLifeState.ALIVE && !controller.IsSwimming() && !controller.IsFalling();
	}

	//------------------------------------------------------------------------------------------------
	override bool CanBePerformedScript(IEntity user)
	{
		return CanBeShownScript(user);
	}

	//------------------------------------------------------------------------------------------------
	override bool CanBroadcastScript()
	{
		return false;
	}

	//------------------------------------------------------------------------------------------------
	override void OnActionStart(IEntity pUserEntity)
	{
		m_BagId = SCR_EntityHelper.EntityToRplId(GetBag());
	}

	//------------------------------------------------------------------------------------------------
	override protected bool OnSaveActionData(ScriptBitWriter writer)
	{
		writer.WriteRplId(m_BagId);
		return true;
	}

	//------------------------------------------------------------------------------------------------
	override protected bool OnLoadActionData(ScriptBitReader reader)
	{
		reader.ReadRplId(m_BagId);
		return true;
	}

	//------------------------------------------------------------------------------------------------
	override float GetActionProgressScript(float fProgress, float timeSlice)
	{
		ChimeraCharacter patient = ChimeraCharacter.Cast(GetOwner());
		SCR_CharacterDamageManagerComponent manager = SCR_CharacterDamageManagerComponent.Cast(patient.GetDamageManager());
		if (!manager || timeSlice <= 0)
			return fProgress;

		// Follow the actual dose. A local timer could finish before the final server tick.
		float delivered = manager.GCSP_GetDeliveredFraction() * GetActionDuration();
		return Math.Max(fProgress, delivered);
	}

	//------------------------------------------------------------------------------------------------
	override void PerformContinuousAction(IEntity pOwnerEntity, IEntity pUserEntity, float timeSlice)
	{
		if (!Replication.IsServer() || timeSlice <= 0 || !CanBePerformedScript(pUserEntity))
			return;

		// A second medic may have replaced the bag while this hold was in progress.
		IEntity bag = GetBag();
		if (!bag || m_BagId == RplId.Invalid() || SCR_EntityHelper.EntityToRplId(bag) != m_BagId)
			return;

		ChimeraCharacter patient = ChimeraCharacter.Cast(pOwnerEntity);
		SCR_CharacterDamageManagerComponent manager = SCR_CharacterDamageManagerComponent.Cast(patient.GetDamageManager());
		if (!manager)
			return;

		SCR_SalineDamageEffect saline = SCR_SalineDamageEffect.Cast(manager.FindDamageEffectOfType(SCR_SalineDamageEffect));
		if (!saline || saline.GetDPS() >= 0)
			return;

		saline.GCSP_Squeeze(manager, bag, timeSlice, GetActionDuration());
	}
}
