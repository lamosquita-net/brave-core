/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

 import ITheme from 'brave-ui/theme/theme-interface'
 import defaultTheme from 'brave-ui/theme/brave-default'
 import IThemeShields from './shields-theme'

 const shieldsLightTheme: ITheme & IThemeShields = {
   ...defaultTheme,
   name: 'Shields light',
   color: {
     ...defaultTheme.color,
     background03: '#F8F9FA',
     text01: '#212529',
     warningIcon: '#EA3A0D',
     // FlyWeb 3.3 (DIRECTIVAS #1322): links and button text in violet
     // (orange on white is 2.1:1), icons and fills in orange.
     interactive05: '#951B81',
     interactive06: '#951B81',
     interactive07: '#7A166A',
     interactive08: '#FF9900',
     focusBorder: '#951B81'
   }
 }

 export default shieldsLightTheme
