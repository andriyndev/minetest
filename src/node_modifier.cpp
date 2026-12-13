#include "node_modifier.h"

u16 NodeModifierManager::add(NodeModifier &&nodeModifier) {
	u16 existing_id;
	if (m_name_id_mapping.getId(nodeModifier.m_name, existing_id)) {
		// Replace if a modifier with the same name already exists
		m_modifiers[existing_id] = std::move(nodeModifier);

		return existing_id;
	}

	if (m_modifiers.size() >= MODIFIER_IGNORE)
		return MODIFIER_IGNORE;

	m_name_id_mapping.set(m_modifiers.size(), nodeModifier.m_name);
	m_modifiers.push_back(std::move(nodeModifier));

	return m_modifiers.size() - 1;
}

u16 NodeModifierManager::getId(const std::string &name) const {
	u16 id;
	bool is_present = m_name_id_mapping.getId(name, id);
	if (is_present)
		return id;
	else
		return MODIFIER_IGNORE;
}

const NodeModifier& NodeModifierManager::get(u16 id) const {
	if (id >= m_modifiers.size())
		return dummy;

	return m_modifiers[id];
}

NodeModifierManager *createNodeModifierManager() {
	return new NodeModifierManager();
}
