/*
 * Bittorrent Client using Qt and libtorrent.
 * Copyright (C) 2021  Mike Tzou (Chocobo1)
 * Copyright (C) 2010  Christophe Dumez <chris@qbittorrent.org>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
 *
 * In addition, as a special exception, the copyright holders give permission to
 * link this program with the OpenSSL project's "OpenSSL" library (or with
 * modified versions of it that use the same license as the "OpenSSL" library),
 * and distribute the linked executables. You must obey the GNU General Public
 * License in all respects for all of the code used other than "OpenSSL".  If you
 * modify file(s), you may extend this exception to your version of the file(s),
 * but you are not obligated to do so. If you do not wish to do so, delete this
 * exception statement from your version.
 */

#include "programupdater.h"

#include <QDebug>
#include <QDesktopServices>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>

#include "base/global.h"
#include "base/net/downloadmanager.h"
#include "base/preferences.h"
#include "base/utils/version.h"
#include "base/version.h"

namespace
{
    // Enhanced X release revision, independent of the upstream/peer version.
    constexpr int RELEASE_REVISION = 2;
}

void ProgramUpdater::checkForUpdates() const
{
    const auto url = u"https://api.github.com/repos/byronlai99/qBittorrent-Enhanced-Edition/releases/latest"_s;
    Net::DownloadManager::instance()->download(
            Net::DownloadRequest(url).userAgent(QStringLiteral("qBittorrent Enhanced X/" QBT_VERSION_2))
            , Preferences::instance()->useProxyForGeneralPurposes(), this, &ProgramUpdater::releaseDownloadFinished);
}

QString ProgramUpdater::getNewVersion() const
{
    return m_newVersion;
}

QString ProgramUpdater::getNewContent() const
{
    return m_content;
}

QString ProgramUpdater::getNextUpdate() const
{
    return m_nextUpdate;
}

void ProgramUpdater::releaseDownloadFinished(const Net::DownloadResult &result)
{
    m_newVersion.clear();
    m_content.clear();
    m_updateURL = QUrl {};
    m_nextUpdate.clear();

    if (result.status == Net::DownloadStatus::Success)
    {
        const auto release = QJsonDocument::fromJson(result.data).object();
        const QString tag = release.value(u"tag_name"_s).toString();
        // Compact tags support single-digit components; use dotted tags for future multi-digit versions.
        const QRegularExpression pattern(u"^(?:v)?(\\d)\\.?(\\d)\\.?(\\d)(?:-r(\\d+))?$|^v?(\\d+)\\.(\\d+)\\.(\\d+)(?:-r(\\d+))?$"_s);
        const auto match = pattern.match(tag);
        if (match.hasMatch() && !release.value(u"draft"_s).toBool() && !release.value(u"prerelease"_s).toBool())
        {
            const int offset = match.captured(1).isEmpty() ? 4 : 0;
            bool revisionOk = true;
            const QString revisionText = match.captured(offset + 4);
            const int revision = revisionText.isEmpty() ? 0 : revisionText.toInt(&revisionOk);
            using Version = Utils::Version<4, 3>;
            const Version remote {match.captured(offset + 1).toInt(), match.captured(offset + 2).toInt(),
                match.captured(offset + 3).toInt(), revision};
            const Version current {QBT_VERSION_MAJOR, QBT_VERSION_MINOR, QBT_VERSION_BUGFIX, RELEASE_REVISION};
            if (revisionOk && remote.isValid())
            {
                if (remote > current)
                {
                    m_newVersion = tag;
                    m_updateURL = QUrl(u"https://github.com/byronlai99/qBittorrent-Enhanced-Edition/releases/tag/"_s + tag);
                }
                emit updateCheckFinished();
                return;
            }
        }
    }

    m_nextUpdate = tr("Unable to check Enhanced X releases.");
    emit updateCheckFinished();
}

bool ProgramUpdater::updateProgram() const
{
    return QDesktopServices::openUrl(m_updateURL);
}
