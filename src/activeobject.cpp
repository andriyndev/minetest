// Luanti
// SPDX-License-Identifier: LGPL-2.1-or-later
// Copyright (C) 2010-2013 celeron55, Perttu Ahola <celeron55@gmail.com>

#include "activeobject.h"
#include "util/serialize.h"
#include "network/networkprotocol.h"

void ActiveObjectMessage::appendTo(std::string &data) const
{
	appendTo(data, LATEST_PROTOCOL_VERSION);
}

void ActiveObjectMessage::appendTo(std::string &data, bool with_node_modifiers) const
{
	const std::string *payload = &datastring;
	if (m_legacy_datastring && !with_node_modifiers)
		payload = &*m_legacy_datastring;

	char idbuf[2];
	writeU16((u8*) idbuf, id);
	data.append(idbuf, sizeof(idbuf));
	data.append(serializeString16(*payload));
}

void AttachmentData::serialize(std::ostream &os, u16 protocol_version) const
{
	// command
	writeU8(os, AO_CMD_ATTACH_TO);
	// parameters
	writeS16(os, parent_id);
	os << serializeString16(bone);
	writeV3F32(os, position);
	writeV3F32(os, rotation);

	if (protocol_version >= 55) // 5.19.0-dev
		writeU8(os, flags);
	else
		writeU8(os, flags & FORCE_VISIBLE);
}

void AttachmentData::deSerialize(std::istream &is)
{
	parent_id = readS16(is);
	bone = deSerializeString16(is);
	position = readV3F32(is);
	rotation = readV3F32(is);

	// can read if the client version >= 5.4.0-dev
	flags = canRead(is) ? readU8(is) : false;
}
