#ifndef PFM2_WINDOW_H_INCLUDED
#define PFM2_WINDOW_H_INCLUDED

#include "JuceHeader.h"
#include <juce_audio_plugin_client/Standalone/juce_StandaloneFilterWindow.h>
#include "../PluginProcessor.h"
#include "../ListProperty.h"
#include "../UI/PreenLookAndFeel.h"
#include "pfmPreset.h"

namespace juce
{

class Pfm2StandalonePluginHolder : public StandalonePluginHolder
{
public:
	Pfm2StandalonePluginHolder(PropertySet* settingsToUse,
		bool takeOwnershipOfSettings = true,
		const String& preferredDefaultDeviceName = String(),
		const AudioDeviceManager::AudioDeviceSetup* preferredSetupOptions = nullptr,
		const Array<PluginInOuts>& channels = Array<PluginInOuts>(),
#if JUCE_ANDROID || JUCE_IOS
		bool shouldAutoOpenMidiDevices = true
#else
		bool shouldAutoOpenMidiDevices = false
#endif
	)
		: StandalonePluginHolder(settingsToUse, takeOwnershipOfSettings,
			preferredDefaultDeviceName, preferredSetupOptions,
			channels, shouldAutoOpenMidiDevices)
	{
		myLookAndFeel = std::make_unique<preenfmLookAndFeel>();
		LookAndFeel::setDefaultLookAndFeel(myLookAndFeel.get());

		presets = std::make_unique<PfmPreset>();

		if (auto* props = settings.get())
			if (auto* p = dynamic_cast<Pfm2AudioProcessor*>(processor.get()))
				p->setPfmType(props->getIntValue("pfmType", 1));
	}

	~Pfm2StandalonePluginHolder() override
	{
		LookAndFeel::setDefaultLookAndFeel(nullptr);
	}

	File getLastSelectedPresetBank() const
	{
		File f;

		if (settings != nullptr)
			f = File(settings->getValue("lastSelectedPresetBank"));

		if (f == File())
			f = File::getSpecialLocation(File::userDocumentsDirectory);

		return f;
	}

	void setLastSelectedPresetBank(const FileChooser& fc)
	{
		if (settings != nullptr)
			settings->setValue("lastSelectedPresetBank", fc.getResult().getFullPathName());
	}

	File getLastSelectedPresetFolder() const
	{
		File f;

		if (settings != nullptr)
			f = File(settings->getValue("lastSelectedPresetFolder"));

		if (f == File())
			f = File::getSpecialLocation(File::userDocumentsDirectory);

		return f;
	}

	void setLastSelectedPresetFolder(const FileChooser& fc)
	{
		if (settings != nullptr)
			settings->setValue("lastSelectedPresetFolder", fc.getResult().getFullPathName());
	}

	void askUserToSavePfmState()
	{
		auto fc = std::make_shared<FileChooser>(TRANS("Save current preset"), getLastFile(), "*.pfm2;*.pfm3;*");

		fc->launchAsync(FileBrowserComponent::saveMode
				| FileBrowserComponent::canSelectFiles
				| FileBrowserComponent::warnAboutOverwriting,
			[this, fc](const FileChooser& chooser)
			{
				if (chooser.getResult() == File())
					return;

				setLastFile(chooser);

				MemoryBlock data;
				processor->getStateInformation(data);

				if (!chooser.getResult().replaceWithData(data.getData(), data.getSize()))
					AlertWindow::showMessageBoxAsync(AlertWindow::WarningIcon,
						TRANS("Error whilst saving"),
						TRANS("Couldn't write to the specified file!"));
			});
	}

	void askUserToLoadPfmState()
	{
		auto fc = std::make_shared<FileChooser>(TRANS("Load a saved preset"), getLastFile(), "*.pfm2;*.pfm3;*");

		fc->launchAsync(FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles,
			[this, fc](const FileChooser& chooser)
			{
				if (chooser.getResult() == File())
					return;

				setLastFile(chooser);

				MemoryBlock data;

				if (chooser.getResult().loadFileAsData(data))
					processor->setStateInformation(data.getData(), (int)data.getSize());
				else
					AlertWindow::showMessageBoxAsync(AlertWindow::WarningIcon,
						TRANS("Error whilst loading"),
						TRANS("Couldn't read from the specified file!"));
			});
	}

	void quickHelp()
	{
		AlertWindow::showMessageBoxAsync(AlertWindow::InfoIcon,
			"Quick Configuration Help",
			"To use with pfm2 2.21 or newer\r\n"
			"         or pfm3 0.105 or newer\r\n\r\n"
			"Check your preenfm settings : \r\n"
			". Midi channels 1, 2, 3 & 4\r\n"
			". Midi thru : No\r\n"
			". Receives : NRPN\r\n"
			". Send : NRPN\r\n\r\n"
			"In the main editor window :\r\n"
			". Click on 'Midi' button to select your midi device\r\n"
			". Select the midi channel (1-16) of the instrument               \r\n"
			"   you want to talk to. \r\n\r\n");
	}

	void deleteFiles()
	{
		// Properties must be the same as in the Panels
		ListProperty filterList("filters", ".filters.xml");
		ListProperty sourceList("sources", ".sources.xml");
		ListProperty destList("dest", ".dest.xml");

		auto messageOptions = MessageBoxOptions()
			.withIconType(AlertWindow::WarningIcon)
			.withTitle("Files reset")
			.withMessage("Save your xml files if you modified them manually\r\n\r\n"
				" . " + sourceList.getFullPathName() + "\r\n"
				" . " + destList.getFullPathName() + "\r\n"
				" . " + filterList.getFullPathName() + "\r\n\r\n\r\n"
				"Click Reset to proceed\r\n\r\n\r\n")
			.withButton("Cancel", 1)
			.withButton("Reset", 2);

		AlertWindow::showAsync(messageOptions, [](int result)
		{
			if (result != 2)
				return;

			ListProperty filterListToReset("filters", ".filters.xml");
			ListProperty sourceListToReset("sources", ".sources.xml");
			ListProperty destListToReset("dest", ".dest.xml");
			filterListToReset.reset();
			sourceListToReset.reset();
			destListToReset.reset();

			AlertWindow::showMessageBoxAsync(AlertWindow::InfoIcon,
				"Restart",
				"Restart the editor\r\n");
		});
	}

	void createPresetFolders();
	void createPfmBank();
	void organizePfmBankFile();

	std::unique_ptr<PfmPreset> presets;
	std::unique_ptr<preenfmLookAndFeel> myLookAndFeel;
};

class StandalonePFM2Window : public StandaloneFilterWindow
{
public:
	StandalonePFM2Window(const String& title,
		Colour backgroundColour,
		PropertySet* settingsToUse)
		: StandaloneFilterWindow(title, backgroundColour,
			std::make_unique<Pfm2StandalonePluginHolder>(settingsToUse))
	{
		setTitleBarButtonsRequired(DocumentWindow::minimiseButton
			| DocumentWindow::closeButton
			| DocumentWindow::maximiseButton, false);
	}

	~StandalonePFM2Window() override
	{
		savePfmType();
	}

	void closeButtonPressed() override
	{
		savePfmType();
		StandaloneFilterWindow::closeButtonPressed();
	}

	void buttonClicked(Button* button) override
	{
		PopupMenu m;
		m.addItem(5, TRANS("Quick Help"));
		m.addSeparator();
		m.addItem(1, TRANS("Midi input"));
		m.addSeparator();
		m.addItem(3, TRANS("Load preset"));
		m.addItem(2, TRANS("Save preset"));

		// Make sure float = 4
		if (sizeof(float) == 4) {
			m.addSeparator();
			m.addItem(9, TRANS("Reorganize a pfm bank file"));
			m.addItem(7, TRANS("Create a pfm bank file from a presets folder"));
			m.addItem(8, TRANS("Create a presets folder from a pfm bank file"));
		}
		m.addSeparator();
		m.addItem(4, TRANS("Reset to default preset"));
		m.addSeparator();
		m.addItem(6, TRANS("Reset settings (list xml files)"));

		m.showMenuAsync(PopupMenu::Options().withTargetComponent(button),
			[this](int result) { handlePfmMenuResult(result); });
	}

private:
	Pfm2StandalonePluginHolder* getPfmHolder() const
	{
		return static_cast<Pfm2StandalonePluginHolder*>(pluginHolder.get());
	}

	void savePfmType()
	{
		if (auto* props = pluginHolder->settings.get())
			if (auto* p = dynamic_cast<Pfm2AudioProcessor*>(pluginHolder->processor.get()))
				props->setValue("pfmType", p->getPfmType());
	}

	void handlePfmMenuResult(int result)
	{
		switch (result) {
		case 1: getPfmHolder()->showAudioSettingsDialog(); break;
		case 2: getPfmHolder()->askUserToSavePfmState(); break;
		case 3: getPfmHolder()->askUserToLoadPfmState(); break;
		case 4: resetToDefaultState(); break;
		case 5: getPfmHolder()->quickHelp(); break;
		case 6: getPfmHolder()->deleteFiles(); break;
		case 7: getPfmHolder()->createPfmBank(); break;
		case 8: getPfmHolder()->createPresetFolders(); break;
		case 9: getPfmHolder()->organizePfmBankFile(); break;
		default: break;
		}
	}

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StandalonePFM2Window)
};

} // namespace juce

#endif   // PFM2_WINDOW_H_INCLUDED
