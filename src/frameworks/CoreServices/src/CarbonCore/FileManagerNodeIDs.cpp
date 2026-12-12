/*
This file is part of Darling.

Copyright (C) 2026 Darling contributors

Darling is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

Darling is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Darling.  If not, see <http://www.gnu.org/licenses/>.
*/

// Catalog node IDs. The catalog calls report a node ID for an item and take a directory ID
// to name its parent; on HFS these are catalog node numbers, which this file gives a
// presentable counterpart: an ID is a number of this process's own, remembered together with
// the path it was handed out for, so a directory ID that a caller got back from
// FSGetCatalogInfo() can be turned into a path again. Only paths this process has looked at
// can be found.
//
// The root directory is the documented fsRtDirID (2) and its parent the documented fsRtParID
// (1); these two are fixed rather than handed out.
//
// Contract: FileManagerInternal.h; tests/src/file_manager_hfs.c (a node ID from
// FSGetCatalogInfo() is usable as a directory ID, and a child's ioFlParID is its
// directory's ioDrDirID) and tests/src/carboncore_find_folder.c.

#include "FileManagerInternal.h"

#include <mutex>
#include <string>
#include <unordered_map>

namespace {

std::mutex g_nodeIDsMutex;
// The path of each node ID this process handed out, and conversely.
std::unordered_map<uint32_t, std::string> g_nodeIDToPath;
std::unordered_map<std::string, uint32_t> g_pathToNodeID;
// 1 and 2 are the documented parent-of-root and root IDs, so the first handed out is 16.
uint32_t g_nextNodeID = 16;

// The parent path of a path: "/" for the items at the top, the directory above otherwise.
std::string parentPath(const std::string& path) {
	size_t slash = path.find_last_of('/');
	if (slash == std::string::npos || slash == 0)
		return "/";
	return path.substr(0, slash);
}

// The ID of a path, handing one out the first time the path is seen. A parent directory is
// remembered with its child, so that the path of a directory ID can be found by walking down
// from any directory the process has looked at.
uint32_t nodeIDOfPathLocked(const std::string& path) {
	if (path.empty() || path == "/")
		return (uint32_t) fsRtDirID;

	auto known = g_pathToNodeID.find(path);
	if (known != g_pathToNodeID.end())
		return known->second;

	uint32_t nodeID = g_nextNodeID++;
	g_pathToNodeID[path] = nodeID;
	g_nodeIDToPath[nodeID] = path;
	return nodeID;
}

} // namespace

// The node ID of an item and the node ID of the directory that holds it. Used by
// FSGetCatalogInfo() for kFSCatInfoNodeID and kFSCatInfoParentDirID, and by FSMakeFSSpec()
// for the parent directory ID of an item.
void nodeIDsForPath(const std::string& path, const struct stat& st, uint32_t* nodeID, uint32_t* parentID) {
	(void) st;

	std::lock_guard<std::mutex> lock(g_nodeIDsMutex);

	if (path.empty() || path == "/") {
		if (nodeID != NULL)
			*nodeID = (uint32_t) fsRtDirID;
		if (parentID != NULL)
			*parentID = (uint32_t) fsRtParID;
		return;
	}

	uint32_t itemID = nodeIDOfPathLocked(path);
	uint32_t holderID = nodeIDOfPathLocked(parentPath(path));

	if (nodeID != NULL)
		*nodeID = itemID;
	if (parentID != NULL)
		*parentID = holderID;
}

// The path of a directory ID this process handed out. False for an ID it never did.
bool dirNodeIDToPath(uint32_t nodeID, std::string& path) {
	std::lock_guard<std::mutex> lock(g_nodeIDsMutex);

	if (nodeID == (uint32_t) fsRtDirID) {
		path = "/";
		return true;
	}

	auto known = g_nodeIDToPath.find(nodeID);
	if (known == g_nodeIDToPath.end())
		return false;

	path = known->second;
	return true;
}