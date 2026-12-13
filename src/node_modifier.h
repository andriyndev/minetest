#pragma once

#include <string>
#include <vector>

#include "irrlichttypes.h"
#include "nameidmapping.h"

static constexpr u16 MODIFIER_IGNORE = UINT16_MAX;

static constexpr u16 MAX_REGISTERED_NODE_MODIFIERS = UINT16_MAX - UINT16_MAX / 10;

struct NodeModifier {
	NodeModifier(const std::string &name, bool is_dummy=false)
			: m_name(name), m_is_dummy(is_dummy) {};

	std::string m_name;
	bool m_is_dummy;

	u64 m_modified_props_mask = 0;

	void serialize(std::ostream &os, u16 protocol_version) const;
	void deSerialize(std::istream &is, u16 protocol_version);
};

class NodeModifierManager {
public:
	NodeModifierManager() {};

	u16 add(NodeModifier &&nodeModifier);
	u16 getId(const std::string &name) const;
	const NodeModifier& get(u16 id) const;

	inline u16 size() const {
		return m_modifiers.size();
	}

	void serialize(std::ostream &os, u16 protocol_version) const;
	void deSerialize(std::istream &is, u16 protocol_version);

private:
	NameIdMapping m_name_id_mapping;
	std::vector<NodeModifier> m_modifiers;
	const inline static NodeModifier dummy{"<unknown>", true};
};

NodeModifierManager *createNodeModifierManager();
