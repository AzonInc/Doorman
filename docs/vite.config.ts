import { defineConfig, type Plugin } from 'vite'
import svgLoader from 'vite-svg-loader'
import Icons from 'unplugin-icons/vite'
import IconsResolver from 'unplugin-icons/resolver'
import Components from 'unplugin-vue-components/vite'

// VitePress strips the static markup from the chunk a page is first loaded with, because it is
// already part of the served HTML. The order pages show most of their markup only after the
// order service has answered, so there it is in neither and parts of the page stay empty
// until the page is opened a second time. Keeps the static markup of these pages in place.
function keepStaticMarkup(pages: RegExp): Plugin {
  return {
    name: 'doorman:keep-static-markup',
    enforce: 'post',
    transform(code, id) {
      if (!pages.test(id.split('?')[0]) || !code.includes('createStaticVNode(')) return
      // VitePress finds the markup by the plain call, a call through .call is left alone
      return { code: code.replace(/\b(\w*createStaticVNode)\(/g, '$1.call(null, '), map: null }
    },
  }
}

export default defineConfig({
  plugins: [
    svgLoader(),
    keepStaticMarkup(/\/order(-management)?\.md$/),
    Icons({
      compiler: 'vue3',
      customCollections: {
        
      },
      autoInstall: true,
      webComponents: {
        autoDefine: true
      }
    }),
    Components({
      // allow auto load markdown components under `.vitepress/theme/components`
      dirs: ['.vitepress/theme/components'],
      extensions: ['vue', 'md'],
      // allow auto import and register components used in markdown
      include: [/\.vue$/, /\.vue\?vue/, /\.md$/],
      dts: 'components.d.ts',
      resolvers: [
        IconsResolver({
          prefix: 'icon',
        }),
      ],
    }),
  ],
})