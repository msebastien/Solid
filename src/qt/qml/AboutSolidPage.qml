// The About page: the application, its license, and the versions of the libraries it runs on
// (the text that the GTK frontend shows as debug information, from the same libsolid API).
//
// FormCard.AboutPage reads a KAboutData-shaped object. Every key it can read is defined here,
// so that no part of the page depends on a missing property. The texts come from Backend.
import QtQuick
import org.kde.kirigami as Kirigami
import org.kde.kirigamiaddons.formcard as FormCard
import Solid.Backend
import "."

FormCard.AboutPage {
    id: page

    // The same contract as DialogPage (this page cannot inherit from it).
    signal released

    readonly property var info: Backend.aboutInfo()

    title: Tr.i18n("About Solid")

    Window.onWindowChanged: {
        if (Window.window === null) {
            page.released();
        }
    }

    Component.onDestruction: page.released()

    aboutData: ({
            "displayName": "Solid",
            "productName": "solid",
            "componentName": "solid",
            "shortDescription": page.info.description,
            "homepage": page.info.website,
            "bugAddress": page.info.issues,
            "version": page.info.version,
            "otherText": "",
            "authors": [
                {
                    "name": page.info.developer,
                    "task": "",
                    "emailAddress": "",
                    "webAddress": page.info.website,
                    "ocsUsername": ""
                }
            ],
            "credits": [],
            "translators": [],
            "licenses": [
                {
                    "name": page.info.licenseName,
                    "text": page.info.licenseText,
                    "spdx": page.info.licenseSpdx
                }
            ],
            "copyrightStatement": page.info.copyright,
            "desktopFileName": page.info.desktopFileName,
            "programLogo": "",
            "releases": []
        })

    // The versions of the libraries and the plugins (the debug information of the GTK About
    // dialog), which a bug report needs.
    FormCard.FormHeader {
        title: Tr.i18n("Debug Information")
    }

    FormCard.FormCard {
        FormCard.AbstractFormDelegate {
            background: null
            contentItem: Kirigami.SelectableLabel {
                text: page.info.debugInfo
                textFormat: Text.PlainText
                font.family: "monospace"
                wrapMode: Text.Wrap
            }
        }
    }
}
