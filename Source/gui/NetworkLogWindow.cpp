#include "NetworkLogWindow.h"
#include "ColorScheme.h"
#include "MessageBoxes.h"

//==============================================================================
// Color Constants
//==============================================================================

const std::array<juce::Colour, 8> NetworkLogWindowContent::ipColorPalette = {
    juce::Colour(0xFF4488CC),  // Blue
    juce::Colour(0xFF44CC88),  // Green
    juce::Colour(0xFFCC8844),  // Orange
    juce::Colour(0xFF8844CC),  // Purple
    juce::Colour(0xFFCC4488),  // Pink
    juce::Colour(0xFF88CC44),  // Lime
    juce::Colour(0xFF44CCCC),  // Cyan
    juce::Colour(0xFFCCCC44)   // Yellow
};

juce::Colour NetworkLogWindowContent::getProtocolColor(WFSNetwork::Protocol protocol)
{
    switch (protocol)
    {
        case WFSNetwork::Protocol::OSC:      return juce::Colour(0xFF4477AA);
        case WFSNetwork::Protocol::OSCQuery: return juce::Colour(0xFF44AA77);
        case WFSNetwork::Protocol::Remote:   return juce::Colour(0xFFAA7744);
        case WFSNetwork::Protocol::ADMOSC:   return juce::Colour(0xFF7744AA);
        case WFSNetwork::Protocol::PSN:      return juce::Colour(0xFFAA4477);
        case WFSNetwork::Protocol::RTTrP:    return juce::Colour(0xFF77AA44);
        case WFSNetwork::Protocol::MQTT:     return juce::Colour(0xFF44AAAA);
        case WFSNetwork::Protocol::MCP:      return juce::Colour(0xFFCC44AA);
        case WFSNetwork::Protocol::GoDot:    return juce::Colour(0xFFDD8833);
        default:                             return juce::Colour(0xFF888888);
    }
}

juce::Colour NetworkLogWindowContent::getTransportColor(WFSNetwork::ConnectionMode transport)
{
    return transport == WFSNetwork::ConnectionMode::TCP
        ? juce::Colour(0xFF44CC88)   // Green for TCP
        : juce::Colour(0xFF4488CC);  // Blue for UDP
}

//==============================================================================
// NetworkLogTableComponent
//==============================================================================

NetworkLogTableComponent::NetworkLogTableComponent()
{
    setupColumns();
    addAndMakeVisible(verticalScrollBar);
    verticalScrollBar.addListener(this);
    verticalScrollBar.setRangeLimits(0.0, 1.0);
}

void NetworkLogTableComponent::setupColumns()
{
    const float us = WfsLookAndFeel::uiScale;
    auto sc = [us](int ref) { return juce::jmax(static_cast<int>(ref * 0.65f), static_cast<int>(ref * us)); };
    columns.clear();
    columns.push_back({ LOC("networkLog.columns.time"), sc(85), false });
    columns.push_back({ LOC("networkLog.columns.direction"), sc(35), false });
    columns.push_back({ LOC("networkLog.columns.ip"), sc(110), false });
    columns.push_back({ LOC("networkLog.columns.port"), sc(50), false });
    columns.push_back({ LOC("networkLog.columns.transport"), sc(45), false });
    columns.push_back({ LOC("networkLog.columns.protocol"), sc(65), false });
    columns.push_back({ LOC("networkLog.columns.origin"), sc(60), false });
    columns.push_back({ LOC("networkLog.columns.address"), sc(180), false });
    columns.push_back({ LOC("networkLog.columns.arguments"), sc(200), true });  // Flexible column
}

void NetworkLogTableComponent::setEntries(const std::vector<WFSNetwork::LogEntry>& newEntries)
{
    bool wasAtBottom = isAtBottom();
    entries = newEntries;
    updateScrollBar();

    // Auto-scroll if user hasn't scrolled away
    if (wasAtBottom && !userScrolledAway)
    {
        scrollToBottom();
    }

    repaint();
}

void NetworkLogTableComponent::setColorProvider(std::function<juce::Colour(const WFSNetwork::LogEntry&)> provider)
{
    colorProvider = std::move(provider);
    repaint();
}

void NetworkLogTableComponent::scrollToTop()
{
    scrollOffset = 0;
    userScrolledAway = true;
    updateScrollBar();
    repaint();
}

void NetworkLogTableComponent::scrollToBottom()
{
    int contentHeight = static_cast<int>(entries.size()) * rowHeight;
    int viewHeight = getHeight() - headerHeight;
    scrollOffset = juce::jmax(0, contentHeight - viewHeight);
    userScrolledAway = false;
    updateScrollBar();
    repaint();
}

bool NetworkLogTableComponent::isAtBottom() const
{
    int contentHeight = static_cast<int>(entries.size()) * rowHeight;
    int viewHeight = getHeight() - headerHeight;
    return scrollOffset >= contentHeight - viewHeight - rowHeight;
}

void NetworkLogTableComponent::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds();

    // Background
    g.fillAll(ColorScheme::get().background);

    // Draw header
    drawHeader(g);

    // Draw rows
    int y = headerHeight;
    int viewHeight = bounds.getHeight() - headerHeight;
    int firstVisibleRow = scrollOffset / rowHeight;
    int startY = -(scrollOffset % rowHeight);

    g.reduceClipRegion(0, headerHeight, bounds.getWidth() - scrollBarWidth, viewHeight);

    for (int i = firstVisibleRow; i < static_cast<int>(entries.size()); ++i)
    {
        int rowY = y + startY + (i - firstVisibleRow) * rowHeight;
        if (rowY > bounds.getHeight())
            break;
        if (rowY + rowHeight < headerHeight)
            continue;

        drawRow(g, i, rowY, entries[static_cast<size_t>(i)]);
    }
}

void NetworkLogTableComponent::drawHeader(juce::Graphics& g)
{
    g.setColour(ColorScheme::get().backgroundAlt);
    g.fillRect(0, 0, getWidth(), headerHeight);

    g.setColour(ColorScheme::get().textPrimary);
    g.setFont(juce::FontOptions(juce::jmax(9.0f, 13.0f * WfsLookAndFeel::uiScale)).withStyle("Bold"));

    int x = textPad;
    int availableWidth = getWidth() - scrollBarWidth;  // Account for scrollbar
    int fixedWidth = 0;
    int flexCount = 0;

    for (const auto& col : columns)
    {
        if (col.flexible)
            flexCount++;
        else
            fixedWidth += col.width;
    }

    int flexWidth = flexCount > 0 ? (availableWidth - fixedWidth) / flexCount : 0;

    for (const auto& col : columns)
    {
        int colWidth = col.flexible ? juce::jmax(col.width, flexWidth) : col.width;
        g.drawText(col.name, x, 0, colWidth - textPad, headerHeight, juce::Justification::centredLeft, true);
        x += colWidth;
    }

    // Header bottom line
    g.setColour(juce::Colour(0xFF3A3A3A));
    g.drawHorizontalLine(headerHeight - 1, 0.0f, static_cast<float>(getWidth()));
}

void NetworkLogTableComponent::drawRow(juce::Graphics& g, int rowIndex, int y, const WFSNetwork::LogEntry& entry)
{
    int availableWidth = getWidth() - scrollBarWidth;

    // Alternate row background
    if (rowIndex % 2 == 1)
    {
        g.setColour(juce::Colour(0xFF252525));
        g.fillRect(0, y, availableWidth, rowHeight);
    }

    // Color tint based on filter mode
    if (colorProvider)
    {
        juce::Colour rowColor = colorProvider(entry);
        g.setColour(rowColor.withAlpha(0.15f));
        g.fillRect(0, y, availableWidth, rowHeight);
    }

    // Rejected entries have red tint
    if (entry.isRejected)
    {
        g.setColour(juce::Colour(0x30AA4444));
        g.fillRect(0, y, availableWidth, rowHeight);
    }

    // Text
    g.setColour(entry.isRejected ? juce::Colour(0xFFCC8888) : ColorScheme::get().textPrimary);
    g.setFont(juce::FontOptions(juce::jmax(8.0f, 12.0f * WfsLookAndFeel::uiScale)));

    int x = textPad;
    int fixedWidth = 0;
    int flexCount = 0;

    for (const auto& col : columns)
    {
        if (col.flexible)
            flexCount++;
        else
            fixedWidth += col.width;
    }

    int flexWidth = flexCount > 0 ? (availableWidth - fixedWidth) / flexCount : 0;

    for (int i = 0; i < static_cast<int>(columns.size()); ++i)
    {
        int colWidth = columns[static_cast<size_t>(i)].flexible
            ? juce::jmax(columns[static_cast<size_t>(i)].width, flexWidth)
            : columns[static_cast<size_t>(i)].width;

        juce::String value = getColumnValue(entry, i);
        g.drawText(value, x, y, colWidth - textPad, rowHeight, juce::Justification::centredLeft, true);
        x += colWidth;
    }
}

juce::String NetworkLogTableComponent::getColumnValue(const WFSNetwork::LogEntry& entry, int columnIndex) const
{
    switch (columnIndex)
    {
        case 0:  // Time
            return entry.timestamp.formatted("%H:%M:%S.") +
                   juce::String(entry.timestamp.getMilliseconds()).paddedLeft('0', 3);
        case 1:  // Direction
            return entry.direction;
        case 2:  // IP
            return entry.ipAddress;
        case 3:  // Port
            return entry.port > 0 ? juce::String(entry.port) : "";
        case 4:  // Transport
            return entry.getTransportString();
        case 5:  // Protocol
            return entry.isRejected ? LOC("networkLog.status.rejected") : entry.getProtocolString();
        case 6:  // Origin
            return entry.getOriginString();
        case 7:  // Address
            return entry.address;
        case 8:  // Arguments
            return entry.isRejected ? entry.rejectReason : entry.arguments;
        default:
            return "";
    }
}

void NetworkLogTableComponent::resized()
{
    rowHeight = juce::jmax(14, static_cast<int>(20.0f * WfsLookAndFeel::uiScale));
    headerHeight = juce::jmax(16, static_cast<int>(24.0f * WfsLookAndFeel::uiScale));
    scrollBarWidth = juce::jmax(10, static_cast<int>(12.0f * WfsLookAndFeel::uiScale));
    textPad = juce::jmax(2, static_cast<int>(4.0f * WfsLookAndFeel::uiScale));
    setupColumns();  // Re-scale column widths
    auto bounds = getLocalBounds();
    verticalScrollBar.setBounds(bounds.getWidth() - scrollBarWidth, headerHeight,
                                 scrollBarWidth, bounds.getHeight() - headerHeight);
    updateScrollBar();
}

void NetworkLogTableComponent::updateScrollBar()
{
    int contentHeight = static_cast<int>(entries.size()) * rowHeight;
    int viewHeight = getHeight() - headerHeight;

    if (contentHeight <= viewHeight)
    {
        verticalScrollBar.setVisible(false);
        scrollOffset = 0;
    }
    else
    {
        verticalScrollBar.setVisible(true);
        double thumbSize = static_cast<double>(viewHeight) / static_cast<double>(contentHeight);
        verticalScrollBar.setCurrentRange(
            static_cast<double>(scrollOffset) / static_cast<double>(contentHeight),
            thumbSize);
    }
}

void NetworkLogTableComponent::mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails& wheel)
{
    int contentHeight = static_cast<int>(entries.size()) * rowHeight;
    int viewHeight = getHeight() - headerHeight;
    int maxScroll = juce::jmax(0, contentHeight - viewHeight);

    int delta = static_cast<int>(wheel.deltaY * 100.0f);
    scrollOffset = juce::jlimit(0, maxScroll, scrollOffset - delta);

    // Track if user manually scrolled away from bottom
    userScrolledAway = !isAtBottom();

    updateScrollBar();
    repaint();
}

void NetworkLogTableComponent::scrollBarMoved(juce::ScrollBar*, double newRangeStart)
{
    int contentHeight = static_cast<int>(entries.size()) * rowHeight;
    scrollOffset = static_cast<int>(newRangeStart * contentHeight);

    userScrolledAway = !isAtBottom();

    repaint();
}

//==============================================================================
// NetworkLogWindowContent
//==============================================================================

NetworkLogWindowContent::NetworkLogWindowContent(WFSNetwork::OSCLogger& log,
                                                   WFSNetwork::OSCManager& osc,
                                                   const juce::File& folder)
    : logger(log)
    , oscManager(osc)
    , projectFolder(folder)
{
    // Logging toggle
    loggingSwitch.setButtonText(LOC("networkLog.controls.logging"));
    loggingSwitch.setToggleState(logger.getEnabled(), juce::dontSendNotification);
    loggingSwitch.onClick = [this]()
    {
        logger.setEnabled(loggingSwitch.getToggleState());
    };
    addAndMakeVisible(loggingSwitch);

    // Hide heartbeat toggle
    hideHeartbeatToggle.setButtonText(LOC("networkLog.controls.hideHeartbeat"));
    hideHeartbeatToggle.setToggleState(true, juce::dontSendNotification);
    hideHeartbeatToggle.onClick = [this]() { applyFilters(); };
    addAndMakeVisible(hideHeartbeatToggle);

    // Clear button
    clearButton.setButtonText(LOC("networkLog.controls.clear"));
    clearButton.onClick = [this]()
    {
        logger.clear();
        allEntries.clear();
        filteredEntries.clear();
        lastKnownEntryCount = 0;
        logTable->setEntries({});
        updateFilterToggles();
    };
    addAndMakeVisible(clearButton);

    // Export button
    exportButton.setButtonText(LOC("networkLog.controls.export"));
    exportButton.onClick = [this]()
    {
        juce::PopupMenu menu;
        menu.addItem(1, LOC("networkLog.exportMenu.exportAll"));
        menu.addItem(2, LOC("networkLog.exportMenu.exportFiltered"));
        menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&exportButton),
            [this](int result)
            {
                if (result == 1)
                    exportToCSV(false);
                else if (result == 2)
                    exportToCSV(true);
            });
    };
    addAndMakeVisible(exportButton);

    // Filter mode selector
    filterModeSelector.addItem(LOC("networkLog.filterModes.tcpUdp"), 1);
    filterModeSelector.addItem(LOC("networkLog.filterModes.protocol"), 2);
    filterModeSelector.addItem(LOC("networkLog.filterModes.clientIp"), 3);
    filterModeSelector.addItem(LOC("networkLog.filterModes.rejected"), 4);
    filterModeSelector.setSelectedId(1, juce::dontSendNotification);
    filterModeSelector.onChange = [this]()
    {
        currentFilterMode = static_cast<NetworkLogFilterMode>(filterModeSelector.getSelectedId() - 1);
        updateFilterToggles();
        applyFilters();
    };
    addAndMakeVisible(filterModeSelector);

    // Navigation buttons
    topButton.onClick = [this]() { logTable->scrollToTop(); };
    bottomButton.onClick = [this]() { logTable->scrollToBottom(); };
    addAndMakeVisible(topButton);
    addAndMakeVisible(bottomButton);

    // Table
    logTable = std::make_unique<NetworkLogTableComponent>();
    logTable->setColorProvider([this](const WFSNetwork::LogEntry& entry)
    {
        return getColorForEntry(entry);
    });
    addAndMakeVisible(*logTable);

    // Initial filter toggles
    updateFilterToggles();

    // Start polling timer (50ms = 20Hz)
    startTimer(50);
}

NetworkLogWindowContent::~NetworkLogWindowContent()
{
    stopTimer();
}

void NetworkLogWindowContent::paint(juce::Graphics& g)
{
    g.fillAll(ColorScheme::get().background);
}

void NetworkLogWindowContent::resized()
{
    const float us = WfsLookAndFeel::uiScale;
    auto sc = [us](int ref) { return juce::jmax(static_cast<int>(ref * 0.65f), static_cast<int>(ref * us)); };

    auto bounds = getLocalBounds();
    int y = sc(8);

    // Top control bar
    int controlHeight = sc(28);
    int x = sc(8);
    int spacing = sc(8);

    loggingSwitch.setBounds(x, y, sc(80), controlHeight);
    x += sc(80) + spacing;

    clearButton.setBounds(x, y, sc(80), controlHeight);
    x += sc(80) + spacing;

    exportButton.setBounds(x, y, sc(90), controlHeight);
    x += sc(90) + spacing;

    filterModeSelector.setBounds(x, y, sc(130), controlHeight);
    x += sc(130) + spacing;

    hideHeartbeatToggle.setBounds(x, y, sc(130), controlHeight);

    // Navigation buttons on right (visually square — compensate for 6px button inset)
    int navBoundsW = controlHeight + 12;  // visual width = controlHeight after 6px inset each side
    bottomButton.setBounds(bounds.getWidth() - navBoundsW - sc(8), y, navBoundsW, controlHeight);
    topButton.setBounds(bounds.getWidth() - navBoundsW * 2 - sc(12), y, navBoundsW, controlHeight);

    y += controlHeight + sc(8);

    // Filter toggles row
    int toggleHeight = sc(24);
    x = sc(8);
    auto toggleFont = juce::Font(juce::FontOptions(juce::jmax(9.0f, 13.0f * us)));
    for (auto* toggle : filterToggles)
    {
        juce::GlyphArrangement glyphs;
        glyphs.addLineOfText(toggleFont, toggle->getButtonText(), 0.0f, 0.0f);
        int textWidth = static_cast<int>(std::ceil(glyphs.getBoundingBox(0, -1, false).getWidth()));
        int toggleWidth = textWidth + sc(32); // checkbox + padding
        toggle->setBounds(x, y, toggleWidth, toggleHeight);
        x += toggleWidth + sc(4);
    }

    y += toggleHeight + sc(8);

    // Table fills remaining space
    logTable->setBounds(sc(8), y, bounds.getWidth() - sc(16), bounds.getHeight() - y - sc(8));
}

void NetworkLogWindowContent::timerCallback()
{
    auto currentCount = logger.getTotalEntryCount();
    if (currentCount != lastKnownEntryCount)
    {
        lastKnownEntryCount = currentCount;
        updateTable();
    }
}

void NetworkLogWindowContent::updateTable()
{
    allEntries = logger.getEntries();

    // Update filter toggles if we have new IPs or protocols
    updateFilterToggles();

    applyFilters();
}

void NetworkLogWindowContent::applyFilters()
{
    WFSNetwork::OSCLogger::Filter filter;

    // Check toggle states
    bool showRx = true, showTx = true;
    bool showUDP = true, showTCP = true;

    for (auto* toggle : filterToggles)
    {
        juce::String name = toggle->getButtonText();
        bool enabled = toggle->getToggleState();

        if (name == LOC("networkLog.filterToggles.incoming")) showRx = enabled;
        else if (name == LOC("networkLog.filterToggles.outgoing")) showTx = enabled;
        else if (name == LOC("networkLog.filterToggles.udp")) showUDP = enabled;
        else if (name == LOC("networkLog.filterToggles.tcp")) showTCP = enabled;
    }

    filter.showRx = showRx;
    filter.showTx = showTx;
    filter.showUDP = showUDP;
    filter.showTCP = showTCP;
    filter.hideHeartbeat = hideHeartbeatToggle.getToggleState();

    // Mode-specific filtering
    if (currentFilterMode == NetworkLogFilterMode::Rejected)
    {
        filter.showRejected = true;
    }
    else if (currentFilterMode == NetworkLogFilterMode::Protocol)
    {
        // Build set of enabled protocols
        for (auto* toggle : filterToggles)
        {
            juce::String name = toggle->getButtonText();
            if (name != LOC("networkLog.filterToggles.incoming") &&
                name != LOC("networkLog.filterToggles.outgoing") && toggle->getToggleState())
            {
                // Protocol names come from getProtocolString() which is not localized
                if (name == "OSC") filter.enabledProtocols.insert(WFSNetwork::Protocol::OSC);
                else if (name == "OSCQuery") filter.enabledProtocols.insert(WFSNetwork::Protocol::OSCQuery);
                else if (name == "Remote") filter.enabledProtocols.insert(WFSNetwork::Protocol::Remote);
                else if (name == "ADM-OSC") filter.enabledProtocols.insert(WFSNetwork::Protocol::ADMOSC);
                else if (name == "PSN") filter.enabledProtocols.insert(WFSNetwork::Protocol::PSN);
                else if (name == "RTTrP") filter.enabledProtocols.insert(WFSNetwork::Protocol::RTTrP);
                else if (name == "QLab") filter.enabledProtocols.insert(WFSNetwork::Protocol::QLab);
                else if (name == "MQTT") filter.enabledProtocols.insert(WFSNetwork::Protocol::MQTT);
                else if (name == "MCP")  filter.enabledProtocols.insert(WFSNetwork::Protocol::MCP);
                else if (name == "Go.dot") filter.enabledProtocols.insert(WFSNetwork::Protocol::GoDot);
            }
        }
    }
    else if (currentFilterMode == NetworkLogFilterMode::ClientIP)
    {
        // Build set of enabled IPs
        for (auto* toggle : filterToggles)
        {
            juce::String name = toggle->getButtonText();
            if (name != LOC("networkLog.filterToggles.incoming") &&
                name != LOC("networkLog.filterToggles.outgoing") && toggle->getToggleState())
            {
                filter.enabledIPs.insert(name);
            }
        }
    }

    filteredEntries = logger.getFilteredEntries(filter);
    logTable->setEntries(filteredEntries);
}

void NetworkLogWindowContent::updateFilterToggles()
{
    // Save current states
    for (auto* toggle : filterToggles)
    {
        toggleStates[toggle->getButtonText()] = toggle->getToggleState();
    }

    std::vector<juce::String> names;
    auto addToggle = [&names](const juce::String& name) { names.push_back(name); };

    switch (currentFilterMode)
    {
        case NetworkLogFilterMode::Transport:
            addToggle(LOC("networkLog.filterToggles.incoming"));
            addToggle(LOC("networkLog.filterToggles.outgoing"));
            addToggle(LOC("networkLog.filterToggles.udp"));
            addToggle(LOC("networkLog.filterToggles.tcp"));
            break;

        case NetworkLogFilterMode::Protocol:
        {
            addToggle(LOC("networkLog.filterToggles.incoming"));
            addToggle(LOC("networkLog.filterToggles.outgoing"));

            // Always present: every Protocol the app knows about. Without
            // this we'd only show toggles for protocols we've already seen
            // entries for — meaning a freshly-opened log with no traffic
            // yet has no toggles at all, and a protocol like MCP that may
            // log infrequently can take a long time to surface a toggle.
            // Discovered-only protocols still merge in below for any
            // future protocol the enum doesn't yet know about.
            std::set<WFSNetwork::Protocol> baseline {
                WFSNetwork::Protocol::OSC,
                WFSNetwork::Protocol::OSCQuery,
                WFSNetwork::Protocol::Remote,
                WFSNetwork::Protocol::ADMOSC,
                WFSNetwork::Protocol::PSN,
                WFSNetwork::Protocol::RTTrP,
                WFSNetwork::Protocol::QLab,
                WFSNetwork::Protocol::MQTT,
                WFSNetwork::Protocol::MCP,
                WFSNetwork::Protocol::GoDot,
            };
            auto seen = logger.getUniqueProtocols();
            baseline.insert(seen.begin(), seen.end());
            for (auto proto : baseline)
            {
                WFSNetwork::LogEntry temp;
                temp.protocol = proto;
                addToggle(temp.getProtocolString());
            }
            break;
        }

        case NetworkLogFilterMode::ClientIP:
        {
            addToggle(LOC("networkLog.filterToggles.incoming"));
            addToggle(LOC("networkLog.filterToggles.outgoing"));

            // Add toggles for unique IPs
            auto ips = logger.getUniqueIPs();
            for (const auto& ip : ips)
            {
                addToggle(ip);

                // Assign color if not already assigned
                if (ipColorMap.find(ip) == ipColorMap.end())
                {
                    ipColorMap[ip] = ipColorPalette[static_cast<size_t>(nextIpColorIndex) % ipColorPalette.size()];
                    nextIpColorIndex++;
                }
            }
            break;
        }

        case NetworkLogFilterMode::Rejected:
            // No toggles for rejected mode - shows all rejected
            break;
    }

    // The poll timer calls this on every new log entry. Recreating the
    // buttons each time destroyed the one under the mouse between press and
    // release, so no filter click landed while traffic was flowing. Leave an
    // unchanged row alone, and keep surviving buttons when it does change.
    bool unchanged = static_cast<int>(names.size()) == filterToggles.size();
    for (size_t i = 0; unchanged && i < names.size(); ++i)
        unchanged = filterToggles[static_cast<int>(i)]->getButtonText() == names[i];
    if (unchanged)
        return;

    juce::OwnedArray<juce::ToggleButton> rebuilt;
    for (const auto& name : names)
    {
        juce::ToggleButton* toggle = nullptr;
        for (int i = 0; i < filterToggles.size(); ++i)
        {
            if (filterToggles[i]->getButtonText() == name)
            {
                toggle = filterToggles.removeAndReturn(i);
                break;
            }
        }

        if (toggle == nullptr)
        {
            toggle = new juce::ToggleButton(name);
            auto it = toggleStates.find(name);
            toggle->setToggleState(it != toggleStates.end() ? it->second : true, juce::dontSendNotification);
            toggle->onClick = [this]() { applyFilters(); };
            addAndMakeVisible(toggle);
        }
        rebuilt.add(toggle);
    }
    filterToggles.swapWith(rebuilt);  // buttons no longer wanted are deleted with 'rebuilt'

    resized();
}

juce::Colour NetworkLogWindowContent::getColorForEntry(const WFSNetwork::LogEntry& entry)
{
    switch (currentFilterMode)
    {
        case NetworkLogFilterMode::Transport:
            return getTransportColor(entry.transport);

        case NetworkLogFilterMode::Protocol:
            return getProtocolColor(entry.protocol);

        case NetworkLogFilterMode::ClientIP:
        {
            auto it = ipColorMap.find(entry.ipAddress);
            if (it != ipColorMap.end())
                return it->second;
            return juce::Colour(0xFF888888);
        }

        case NetworkLogFilterMode::Rejected:
            return juce::Colour(0xFFAA4444);

        default:
            return juce::Colour(0xFF888888);
    }
}

void NetworkLogWindowContent::exportToCSV(bool filteredOnly)
{
    auto timestamp = juce::Time::getCurrentTime().formatted("%Y%m%d_%H%M%S");
    auto filename = "network_log_" + timestamp + ".csv";

    juce::File exportFile;
    if (projectFolder.exists())
    {
        exportFile = projectFolder.getChildFile(filename);
    }
    else
    {
        // Fallback to desktop
        exportFile = juce::File::getSpecialLocation(juce::File::userDesktopDirectory).getChildFile(filename);
    }

    juce::FileOutputStream output(exportFile);
    if (!output.openedOk())
    {
        MessageBoxes::showMessageBoxAsync(juce::MessageBoxIconType::WarningIcon,
            LOC("networkLog.dialogs.exportFailedTitle"),
            LOC("networkLog.dialogs.exportFailedMessage").replace("{path}", exportFile.getFullPathName()));
        return;
    }

    // Header
    output.writeText("Timestamp,Direction,IP,Port,Transport,Protocol,Origin,Address,Arguments,Rejected,RejectReason\n",
                     false, false, nullptr);

    // Data
    const auto& entries = filteredOnly ? filteredEntries : allEntries;
    for (const auto& entry : entries)
    {
        juce::String line;
        line += "\"" + entry.timestamp.formatted("%Y-%m-%d %H:%M:%S.") +
                juce::String(entry.timestamp.getMilliseconds()).paddedLeft('0', 3) + "\",";
        line += "\"" + entry.direction + "\",";
        line += "\"" + entry.ipAddress + "\",";
        line += juce::String(entry.port) + ",";
        line += "\"" + entry.getTransportString() + "\",";
        line += "\"" + entry.getProtocolString() + "\",";
        line += "\"" + entry.getOriginString() + "\",";
        line += "\"" + entry.address.replace("\"", "\"\"") + "\",";
        line += "\"" + entry.arguments.replace("\"", "\"\"") + "\",";
        line += entry.isRejected ? "true" : "false";
        line += ",\"" + entry.rejectReason.replace("\"", "\"\"") + "\"";
        line += "\n";

        output.writeText(line, false, false, nullptr);
    }

    output.flush();

    MessageBoxes::showMessageBoxAsync(juce::MessageBoxIconType::InfoIcon,
        LOC("networkLog.dialogs.exportCompleteTitle"),
        LOC("networkLog.dialogs.exportCompleteMessage").replace("{path}", exportFile.getFullPathName()));
}
