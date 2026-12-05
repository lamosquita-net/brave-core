// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import '//resources/brave/leo.bundle.js'

import {CrLitElement, css} from '//resources/lit/v3_0/lit.rollup.js';
import type {CSSResultGroup} from '//resources/lit/v3_0/lit.rollup.js';

import {getHtml} from './cr_toggle.html.js';

export const MOVE_THRESHOLD_PX: number = 5;

export class CrToggleElement extends CrLitElement {
  static get is() {
    return 'cr-toggle';
  }

  declare $: {
    toggle: HTMLElement
    knob: HTMLElement
  }

  // FlyWeb 3.3 (Titín, 05-12): the toggle is FlyWeb's orange when on, in
  // light and dark, with the same ring and glow as buttons on keyboard focus.
  // Leo's toggle has no focus style of its own.
  static override get styles(): CSSResultGroup {
    return css`
      leo-toggle {
        --leo-toggle-checked-color: var(--fw-orange, rgb(255, 153, 0));
        --leo-toggle-checked-color-hover: var(--fw-orange, rgb(255, 153, 0));
      }

      :host(:focus-within) leo-toggle {
        border-radius: var(--leo-radius-full);
        box-shadow: 0 0 0 2px var(--cr-focus-outline-color,
                        var(--fw-focus-ring)),
                    0 0 12px 2px rgba(255, 153, 0, .6);
      }
    `
  }

  override render() {
    return getHtml.bind(this)();
  }

  static override get properties() {
    return {
      checked: {
        type: Boolean,
        reflect: true,
        notify: true,
      },

      disabled: {
        type: Boolean,
        reflect: true,
      },
    };
  }

  accessor checked: boolean = false;
  accessor disabled: boolean = false;

  override firstUpdated(){
    this.addEventListener('click', e => {
      // Prevent |click| event from bubbling. It can cause parents of this
      // elements to erroneously re-toggle this control.
      e.stopPropagation();
      e.preventDefault();
    })
  }

  // The Nala event looks a bit different to the Chromium one, so we need to
  // convert it.
  async onChange_(e: { checked: boolean }) {
    this.checked = e.checked

    // Yield, so that 'checked-changed' (originating from `notify: 'true'`) fire
    // before the 'change' event below, which guarantees that any Polymer parent
    // with 2-way bindings on the `checked` attribute are updated first.
    await this.updateComplete

    this.fire('change', this.checked)
  }
}

declare global {
  interface HTMLElementTagNameMap {
    'cr-toggle': CrToggleElement;
  }
}

customElements.define(CrToggleElement.is, CrToggleElement);
