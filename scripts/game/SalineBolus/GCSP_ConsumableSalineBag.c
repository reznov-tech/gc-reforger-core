[BaseContainerProps()]
modded class SCR_ConsumableSalineBag : SCR_ConsumableEffectHealthItems
{
	//------------------------------------------------------------------------------------------------
	override ItemUseParameters GetAnimationParameters(IEntity item, notnull IEntity target, ECharacterHitZoneGroup group = ECharacterHitZoneGroup.VIRTUAL)
	{
		ItemUseParameters params = super.GetAnimationParameters(item, target, group);
		ChimeraCharacter patient = ChimeraCharacter.Cast(target);
		if (!params || !patient || (group != ECharacterHitZoneGroup.LEFTARM && group != ECharacterHitZoneGroup.RIGHTARM))
			return params;

		SCR_CharacterDamageManagerComponent manager = SCR_CharacterDamageManagerComponent.Cast(patient.GetDamageManager());
		if (manager)
			params.SetIntParam(manager.FindAssociatedBandagingBodyPart(group));

		return params;
	}

	//------------------------------------------------------------------------------------------------
	override void ApplyEffect(notnull IEntity target, notnull IEntity user, IEntity item, ItemUseParameters animParams)
	{
		ChimeraCharacter patient = ChimeraCharacter.Cast(target);
		if (!patient || !item)
			return;

		SCR_CharacterDamageManagerComponent manager = SCR_CharacterDamageManagerComponent.Cast(patient.GetDamageManager());
		if (!manager || !manager.GetBloodHitZone())
			return;

		// The stock effect always chooses the right slot, including for untargeted use.
		if (!animParams || manager.FindAssociatedHitZoneGroup(animParams.GetIntParam()) != ECharacterHitZoneGroup.LEFTARM)
		{
			super.ApplyEffect(target, user, item, animParams);
			return;
		}

		InventoryItemComponent inventoryItem = InventoryItemComponent.Cast(item.FindComponent(InventoryItemComponent));
		if (inventoryItem)
			inventoryItem.RequestUserLock(user, false);

		SCR_SalineStorageComponent storage = SCR_SalineStorageComponent.Cast(user.FindComponent(SCR_SalineStorageComponent));
		if (storage && storage.AddSalineBagToSlot(target, ECharacterHitZoneGroup.LEFTARM, item, m_fItemRegenerationDuration))
			AddConsumableDamageEffects(patient, user);
	}
}
