import type {ReactNode} from 'react';
import useBaseUrl from '@docusaurus/useBaseUrl';

export default function Glossaire({terme, children}: {terme?: string; children: string}): ReactNode {
  const page = useBaseUrl('/construction/glossaire');
  const annonce = terme ? 'définition dans le glossaire, nouvel onglet' : 'nouvel onglet';
  return (
    <a className="lien-glossaire" href={terme ? `${page}#${terme}` : page}
      target="_blank" rel="noopener noreferrer" aria-label={`${children}, ${annonce}`}>
      {children}<span className="lien-glossaire-fleche" aria-hidden="true">↗</span>
    </a>
  );
}

export function RepereGlossaire(): ReactNode {
  return (
    <p className="repere-glossaire">
      Les mots soulignés en bleu ouvrent le <Glossaire>glossaire</Glossaire> dans un nouvel onglet.
    </p>
  );
}
