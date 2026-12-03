import {themes as prismThemes} from 'prism-react-renderer';
import type {Config} from '@docusaurus/types';
import type * as Preset from '@docusaurus/preset-classic';

const config: Config = {
  title: 'Fairest One',
  tagline: 'Journal de conception du miroir connecté',
  favicon: 'img/favicon.png',
  future: {v4: true},
  url: 'https://fairest-one.vercel.app',
  baseUrl: '/',
  organizationName: 'SabSab93',
  projectName: 'Fairest-One',
  onBrokenLinks: 'throw',
  i18n: {
    defaultLocale: 'fr',
    locales: ['fr'],
  },
  markdown: {
    mermaid: true,
  },
  plugins: [
    () => ({
      name: 'arduino-source',
      configureWebpack: () => ({
        module: {rules: [{test: /\.(ino|h)$/, type: 'asset/source'}]},
      }),
    }),
  ],
  themes: ['@docusaurus/theme-mermaid'],
  presets: [
    [
      'classic',
      {
        docs: {
          sidebarPath: './sidebars.ts',
          routeBasePath: 'construction',
          editUrl:
            'https://github.com/SabSab93/Fairest-One/edit/main/documentation/',
        },
        blog: false,
        theme: {
          customCss: './src/css/custom.css',
        },
      } satisfies Preset.Options,
    ],
  ],
  themeConfig: {
    metadata: [
      {
        name: 'keywords',
        content: 'Fairest One, miroir connecté, IoT, ESP32, impression 3D',
      },
    ],
    colorMode: {
      defaultMode: 'light',
      disableSwitch: true,
      respectPrefersColorScheme: false,
    },
    navbar: {
      title: 'FAIREST ONE',
      logo: {alt: '', src: 'img/favicon.png', width: 40, height: 40},
      items: [
        {
          type: 'docSidebar',
          sidebarId: 'buildJournal',
          position: 'left',
          label: 'Journal de fabrication',
        },
        {
          to: '/construction/mise-en-route',
          position: 'left',
          label: 'Mise en route',
        },
        {
          href: 'https://github.com/SabSab93/Fairest-One',
          label: 'GitHub',
          position: 'right',
        },
      ],
    },
    footer: {
      style: 'light',
      links: [],
      copyright:
        'MyDigitalSchool Grenoble · 2026 | Valérie RASOLOFOARISON & Sabrina HAMMADI',
    },
    prism: {
      theme: prismThemes.github,
      darkTheme: prismThemes.github,
      additionalLanguages: ['cpp'],
    },
  } satisfies Preset.ThemeConfig,
};

export default config;
