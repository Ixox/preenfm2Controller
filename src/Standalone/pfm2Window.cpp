/*
* Copyright 2020 Xavier Hosxe
*
* Author: Xavier Hosxe (xavier <dot> hosxe
*                      (at) g m a i l <dot> com)
*
* This program is free software: you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation, either version 3 of the License, or
* (at your option) any later version.
* This program is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even the implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
* GNU General Public License for more details.
* You should have received a copy of the GNU General Public License
* along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "pfm2Window.h"


void juce::Pfm2StandalonePluginHolder::createPresetFolders() {
	auto myChooser = std::make_shared<FileChooser>("Create presets folder from a preenfm bank",
		getLastSelectedPresetFolder(),
		"*.bnk");

	myChooser->launchAsync(FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles,
		[this, myChooser](const FileChooser& fc)
		{
			if (fc.getResult() == File())
				return;

			setLastSelectedPresetFolder(fc);

			presets->savePresetsFolder(fc.getResult());
		});
}

void juce::Pfm2StandalonePluginHolder::createPfmBank() {
	auto myChooser = std::make_shared<FileChooser>("Create bank from a presets folder",
		getLastSelectedPresetBank());

	myChooser->launchAsync(FileBrowserComponent::openMode | FileBrowserComponent::canSelectDirectories,
		[this, myChooser](const FileChooser& fc)
		{
			if (fc.getResult() == File())
				return;

			setLastSelectedPresetBank(fc);

			presets->savePfmBankFile(fc.getResult());
		});
}

void juce::Pfm2StandalonePluginHolder::organizePfmBankFile() {
	auto myChooser = std::make_shared<FileChooser>("Choose the bank to reorgnize",
		getLastSelectedPresetFolder(),
		"*.bnk");

	myChooser->launchAsync(FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles,
		[this, myChooser](const FileChooser& fc)
		{
			if (fc.getResult() == File())
				return;

			setLastSelectedPresetFolder(fc);

			presets->organizeBank(fc.getResult());
		});
}