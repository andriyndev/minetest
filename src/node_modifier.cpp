#include "node_modifier.h"
#include "util/serialize.h"

void NodeModifier::serialize(std::ostream &os, u16 protocol_version) const {
	writeU64(os, m_modified_props_mask);
	writeS8(os, m_is_dummy);
}

void NodeModifier::deSerialize(std::istream &is, u16 protocol_version) {
	m_modified_props_mask = readU64(is);
	m_is_dummy = readS8(is);
}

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

void NodeModifierManager::serialize(std::ostream &os, u16 protocol_version) const {
	u16 size = m_modifiers.size();
	writeU16(os, size);

	for (u16 i = 0; i < size; i++) {
		const NodeModifier& cur = m_modifiers[i];
		os << serializeString16(cur.m_name);
		cur.serialize(os, protocol_version);
	}
}

void NodeModifierManager::deSerialize(std::istream &is, u16 protocol_version) {
	u16 modifiers_num = readU16(is);

	m_modifiers.clear();
	m_name_id_mapping.clear();
	m_modifiers.reserve(modifiers_num);

	for (u16 i = 0; i < modifiers_num; i++) {
		std::string name = deSerializeString16(is);
		if (name.empty()) {
			throw SerializationError("NodeModifierManager::deSerialize(): "
				"The name of the node modifier is empty");
		}

		u16 existing_id;
		if (m_name_id_mapping.getId(name, existing_id)) {
			throw SerializationError("NodeModifierManager::deSerialize(): "
				"Node modifier with the name " + name + " was already deserialized");
		}

		m_name_id_mapping.set(m_modifiers.size(), name);
		m_modifiers.emplace_back(name);
		m_modifiers[i].deSerialize(is, protocol_version);
	}
}

NodeModifierManager *createNodeModifierManager() {
	return new NodeModifierManager();
}
